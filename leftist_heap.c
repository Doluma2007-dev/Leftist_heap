#include "leftist_heap.h"
#include <stdio.h>
#include <stdlib.h>

static int node_npl(const HeapNode *node) {
    return node ? node->npl : -1;
}

static HeapNode *merge_nodes(HeapNode *a, HeapNode *b) {
    HeapNode *tmp;

    if (!a) return b;
    if (!b) return a;

    /* В корне всегда находится меньший элемент. */
    if (a->key > b->key) {
        tmp = a;
        a = b;
        b = tmp;
    }

    a->right = merge_nodes(a->right, b);

    /* Правое поддерево должно быть не выше левого по NPL. */
    if (node_npl(a->left) < node_npl(a->right)) {
        tmp = a->left;
        a->left = a->right;
        a->right = tmp;
    }

    a->npl = node_npl(a->right) + 1;
    return a;
}

static HeapNode *create_node(int key) {
    HeapNode *node = (HeapNode *)malloc(sizeof(HeapNode));
    if (!node) return NULL;

    node->key = key;
    node->npl = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void heap_init(LeftistHeap *heap) {
    if (!heap) return;
    heap->root = NULL;
    heap->size = 0;
}

bool heap_is_empty(const LeftistHeap *heap) {
    return !heap || heap->root == NULL;
}

size_t heap_size(const LeftistHeap *heap) {
    return heap ? heap->size : 0;
}

bool heap_find_min(const LeftistHeap *heap, int *result) {
    if (heap_is_empty(heap) || !result) return false;
    *result = heap->root->key;
    return true;
}

bool heap_insert(LeftistHeap *heap, int key) {
    HeapNode *node;
    if (!heap) return false;

    node = create_node(key);
    if (!node) return false;

    heap->root = merge_nodes(heap->root, node);
    heap->size++;
    return true;
}

bool heap_delete_min(LeftistHeap *heap, int *result) {
    HeapNode *old_root;

    if (heap_is_empty(heap)) return false;

    old_root = heap->root;
    if (result) *result = old_root->key;

    heap->root = merge_nodes(old_root->left, old_root->right);
    free(old_root);
    heap->size--;
    return true;
}

void heap_merge(LeftistHeap *destination, LeftistHeap *source) {
    if (!destination || !source || destination == source) return;

    destination->root = merge_nodes(destination->root, source->root);
    destination->size += source->size;

    /* После слияния исходная куча становится пустой. */
    source->root = NULL;
    source->size = 0;
}

/* Больше узлов не печатаем: вывод нечитаем, а глубина рекурсии
 * в print_tree может достигать числа элементов. */
#define PRINT_LIMIT 1000

static void print_tree(const HeapNode *node, int depth, const char *branch) {
    int i;
    if (!node) return;

    for (i = 0; i < depth; ++i) printf("    ");
    printf("%s%d [NPL=%d]\n", branch, node->key, node->npl);

    print_tree(node->left, depth + 1, "L-- ");
    print_tree(node->right, depth + 1, "R-- ");
}

void heap_print(const LeftistHeap *heap) {
    if (heap_is_empty(heap)) {
        printf("Куча пуста.\n");
        return;
    }
    if (heap->size > PRINT_LIMIT) {
        printf("Дерево слишком большое для вывода: %zu элементов (максимум %d).\n",
               heap->size, PRINT_LIMIT);
        return;
    }
    printf("Дерево (корень — минимальный элемент):\n");
    print_tree(heap->root, 0, "");
}

/* Обход без рекурсии: левая ветвь может иметь длину O(n),
 * и рекурсия переполнила бы стек вызовов. */
bool heap_validate(const LeftistHeap *heap) {
    const HeapNode **stack;
    size_t top = 0, count = 0;
    bool ok = true;

    if (!heap) return false;
    if (!heap->root) return heap->size == 0;
    if (heap->size == 0) return false;

    stack = malloc(heap->size * sizeof *stack);
    if (!stack) return false;
    stack[top++] = heap->root;

    while (ok && top > 0) {
        const HeapNode *node = stack[--top];
        const HeapNode *child[2] = {node->left, node->right};
        int i;

        count++;
        if (node_npl(node->left) < node_npl(node->right) ||
            node->npl != node_npl(node->right) + 1)
            ok = false;

        for (i = 0; ok && i < 2; ++i) {
            if (!child[i]) continue;
            if (child[i]->key < node->key || count + top >= heap->size)
                ok = false;
            else
                stack[top++] = child[i];
        }
    }

    free(stack);
    return ok && count == heap->size;
}

/* Освобождение за O(n) без рекурсии и без дополнительной памяти:
 * правыми поворотами убираем левого потомка, затем удаляем узел. */
static void clear_nodes(HeapNode *node) {
    while (node) {
        if (node->left) {
            HeapNode *left = node->left;
            node->left = left->right;
            left->right = node;
            node = left;
        } else {
            HeapNode *right = node->right;
            free(node);
            node = right;
        }
    }
}

void heap_clear(LeftistHeap *heap) {
    if (!heap) return;
    clear_nodes(heap->root);
    heap->root = NULL;
    heap->size = 0;
}
