#include "leftist_heap.h"
#include "benchmark.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool read_int(int *out) {
    char line[128];

    while (fgets(line, sizeof line, stdin)) {
        char *end;
        long v;

        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        } else {
            errno = 0;
            v = strtol(line, &end, 10);
            if (end != line && errno != ERANGE && v >= INT_MIN && v <= INT_MAX) {
                while (isspace((unsigned char)*end)) end++;
                if (*end == '\0') {
                    *out = (int)v;
                    return true;
                }
            }
        }
        printf("Некорректный ввод, введите одно целое число: ");
    }
    return false;
}

static void print_menu(void) {
    printf("\nLEFTIST HEAP\n");
    printf("1. Добавить элемент\n");
    printf("2. Посмотреть минимум\n");
    printf("3. Удалить минимум\n");
    printf("4. Показать дерево\n");
    printf("5. Объединить с другой кучей\n");
    printf("6. Проверить свойства кучи\n");
    printf("7. Показать размер\n");
    printf("8. Эксперимент производительности\n");
    printf("0. Выход\n");
    printf("Выберите действие: ");
}

static void merge_with_input(LeftistHeap *heap) {
    LeftistHeap other;
    int n, value, i;

    heap_init(&other);
    printf("Сколько элементов добавить во вторую кучу? ");
    if (!read_int(&n) || n < 0) {
        printf("Некорректное количество.\n");
        return;
    }

    for (i = 0; i < n; ++i) {
        printf("Элемент %d: ", i + 1);
        if (!read_int(&value)) {
            printf("Ввод прерван.\n");
            heap_clear(&other);
            return;
        }
        if (!heap_insert(&other, value)) {
            printf("Не удалось выделить память.\n");
            heap_clear(&other);
            return;
        }
    }

    heap_merge(heap, &other);
    printf("Кучи объединены. Размер первой кучи: %zu\n", heap_size(heap));
    heap_clear(&other);
}

int main(void) {
    LeftistHeap heap;
    int choice, value;

    heap_init(&heap);

    for (;;) {
        print_menu();

        if (!read_int(&choice)) {
            printf("\nВвод закончен. Завершение программы.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Введите целое число: ");
                if (!read_int(&value)) {
                    printf("Ввод прерван.\n");
                    heap_clear(&heap);
                    return EXIT_FAILURE;
                }
                if (heap_insert(&heap, value))
                    printf("Элемент %d добавлен.\n", value);
                else
                    printf("Ошибка выделения памяти.\n");
                break;

            case 2:
                if (heap_find_min(&heap, &value))
                    printf("Минимальный элемент: %d\n", value);
                else
                    printf("Куча пуста.\n");
                break;

            case 3:
                if (heap_delete_min(&heap, &value))
                    printf("Удалён минимальный элемент: %d\n", value);
                else
                    printf("Куча пуста.\n");
                break;

            case 4:
                heap_print(&heap);
                break;

            case 5:
                merge_with_input(&heap);
                break;

            case 6:
                if (heap_validate(&heap))
                    printf("Куча корректна: свойства порядка и левосторонности соблюдены.\n");
                else
                    printf("Обнаружено нарушение структуры!\n");
                break;

            case 7:
                printf("Количество элементов: %zu\n", heap_size(&heap));
                break;

            case 8:
                run_benchmark();
                break;

            case 0:
                heap_clear(&heap);
                printf("Память освобождена. Завершение программы.\n");
                return EXIT_SUCCESS;

            default:
                printf("Неизвестная команда.\n");
        }
    }

    heap_clear(&heap);
    /* Конец ввода — обычное завершение, сбой чтения — ошибка. */
    return ferror(stdin) ? EXIT_FAILURE : EXIT_SUCCESS;
}
