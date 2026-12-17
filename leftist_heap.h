#ifndef LEFTIST_HEAP_H
#define LEFTIST_HEAP_H

#include <stdbool.h>
#include <stddef.h>

typedef struct HeapNode {
    int key;
    int npl;
    struct HeapNode *left;
    struct HeapNode *right;
} HeapNode;

typedef struct {
    HeapNode *root;
    size_t size;
} LeftistHeap;

void heap_init(LeftistHeap *heap);
bool heap_is_empty(const LeftistHeap *heap);
size_t heap_size(const LeftistHeap *heap);
bool heap_find_min(const LeftistHeap *heap, int *result);
bool heap_insert(LeftistHeap *heap, int key);
bool heap_delete_min(LeftistHeap *heap, int *result);
void heap_merge(LeftistHeap *destination, LeftistHeap *source);
void heap_print(const LeftistHeap *heap);
bool heap_validate(const LeftistHeap *heap);
void heap_clear(LeftistHeap *heap);

#endif
