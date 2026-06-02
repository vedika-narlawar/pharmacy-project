#ifndef HEAP_H
#define HEAP_H

#define MAX_HEAP_SIZE 100

typedef struct HeapNode {
    char batch_id[20];
    char medicine_name[50];
    char expiry_date[11]; // YYYY-MM-DD
    int quantity;
} HeapNode;

typedef struct MinHeap {
    HeapNode data[MAX_HEAP_SIZE];
    int size;
} MinHeap;

// Function declarations
void heap_init(MinHeap* heap);
int heap_is_empty(MinHeap* heap);
int heap_is_full(MinHeap* heap);
void heap_insert(MinHeap* heap, HeapNode node);
HeapNode heap_extract_min(MinHeap* heap);
HeapNode* heap_peek(MinHeap* heap);
void heapify_up(MinHeap* heap, int index);
void heapify_down(MinHeap* heap, int index);
void heap_display(MinHeap* heap);
int compare_dates(const char* date1, const char* date2);

#endif