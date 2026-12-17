#include "benchmark.h"
#include "leftist_heap.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RUNS 5

typedef enum { RANDOM_KEYS, ASCENDING, DESCENDING } Order;

static double elapsed_ms(clock_t start, clock_t finish) {
    return 1000.0 * (double)(finish - start) / (double)CLOCKS_PER_SEC;
}

/* xorshift32: в отличие от rand() (в MinGW максимум 32767),
 * даёт 31-битные ключи на всех платформах. */
static int random_key(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return (int)(x >> 1);
}

static size_t right_path(const LeftistHeap *heap) {
    size_t length = 0;
    const HeapNode *node;
    for (node = heap->root; node; node = node->right) length++;
    return length;
}

static int make_key(Order order, size_t i, size_t n, uint32_t *state) {
    if (order == ASCENDING) return (int)i;
    if (order == DESCENDING) return (int)(n - i);
    return random_key(state);
}

/* Одна серия: n вставок, затем n удалений минимума. */
static int run_once(Order order, size_t n, uint32_t seed,
                    double *ins, double *del, size_t *path) {
    LeftistHeap heap;
    size_t i;
    int value, previous = 0;
    clock_t start;

    heap_init(&heap);
    start = clock();
    for (i = 0; i < n; ++i) {
        if (!heap_insert(&heap, make_key(order, i, n, &seed))) goto fail;
    }
    *ins += elapsed_ms(start, clock());

    if (!heap_validate(&heap)) goto fail;
    *path = right_path(&heap);

    start = clock();
    for (i = 0; i < n; ++i) {
        if (!heap_delete_min(&heap, &value) || (i > 0 && value < previous))
            goto fail;
        previous = value;
    }
    *del += elapsed_ms(start, clock());
    return 1;

fail:
    heap_clear(&heap);
    return 0;
}

void run_benchmark(void) {
    const size_t sizes[] = {10000, 50000, 100000, 250000, 500000, 1000000};
    const char *names[] = {"Случайные ключи", "По возрастанию", "По убыванию"};
    size_t c;
    int order, r;

    printf("\n=== Экспериментальное исследование Leftist Heap ===\n");
    printf("Среднее по %d запускам, время CPU в мс.\n", RUNS);

    for (order = RANDOM_KEYS; order <= DESCENDING; ++order) {
        printf("\n%s\n", names[order]);
        printf("N | вставка, мс | удаление, мс | мкс/вставка | мкс/удаление | правый путь\n");

        for (c = 0; c < sizeof(sizes) / sizeof(sizes[0]); ++c) {
            double ins = 0.0, del = 0.0;
            size_t n = sizes[c], path = 0;

            for (r = 0; r < RUNS; ++r) {
                if (!run_once((Order)order, n, 2026u + (uint32_t)r,
                              &ins, &del, &path)) {
                    fprintf(stderr, "Ошибка: нехватка памяти или нарушение кучи.\n");
                    return;
                }
            }
            ins /= RUNS;
            del /= RUNS;
            printf("%zu | %.2f | %.2f | %.3f | %.3f | %zu\n", n, ins, del,
                   1000.0 * ins / (double)n, 1000.0 * del / (double)n, path);
        }
    }
    printf("\nВсе проверки корректности пройдены.\n");
}
