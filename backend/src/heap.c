#include <stdio.h>
#include <string.h>
#include "../include/heap.h"

void heap_init(MinHeap* heap) {
    heap->size = 0;
}

int heap_is_empty(MinHeap* heap) {
    return heap->size == 0;
}

int heap_is_full(MinHeap* heap) {
    return heap->size >= MAX_HEAP_SIZE;
}

int compare_dates(const char* date1, const char* date2) {
    return strcmp(date1, date2);
}

void heapify_up(MinHeap* heap, int index) {
    if (index == 0) return;
    
    int parent = (index - 1) / 2;
    
    if (compare_dates(heap->data[index].expiry_date, heap->data[parent].expiry_date) < 0) {
        HeapNode temp = heap->data[index];
        heap->data[index] = heap->data[parent];
        heap->data[parent] = temp;
        heapify_up(heap, parent);
    }
}

void heapify_down(MinHeap* heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    
    if (left < heap->size && 
        compare_dates(heap->data[left].expiry_date, heap->data[smallest].expiry_date) < 0) {
        smallest = left;
    }
    
    if (right < heap->size && 
        compare_dates(heap->data[right].expiry_date, heap->data[smallest].expiry_date) < 0) {
        smallest = right;
    }
    
    if (smallest != index) {
        HeapNode temp = heap->data[index];
        heap->data[index] = heap->data[smallest];
        heap->data[smallest] = temp;
        heapify_down(heap, smallest);
    }
}

void heap_insert(MinHeap* heap, HeapNode node) {
    if (heap_is_full(heap)) {
        printf("Heap is full!\n");
        return;
    }
    
    heap->data[heap->size] = node;
    heapify_up(heap, heap->size);
    heap->size++;
}

HeapNode heap_extract_min(MinHeap* heap) {
    HeapNode empty = {0};
    
    if (heap_is_empty(heap)) {
        printf("Heap is empty!\n");
        return empty;
    }
    
    HeapNode min = heap->data[0];
    heap->data[0] = heap->data[heap->size - 1];
    heap->size--;
    heapify_down(heap, 0);
    
    return min;
}

HeapNode* heap_peek(MinHeap* heap) {
    if (heap_is_empty(heap)) {
        return NULL;
    }
    return &heap->data[0];
}

void heap_display(MinHeap* heap) {
    if (heap_is_empty(heap)) {
        printf("Heap is empty.\n");
        return;
    }
    
    printf("\n=== EXPIRY HEAP (Earliest First) ===\n");
    printf("%-15s %-25s %-12s %-10s\n", "Batch ID", "Medicine", "Expiry Date", "Quantity");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < heap->size; i++) {
        printf("%-15s %-25s %-12s %-10d\n",
               heap->data[i].batch_id,
               heap->data[i].medicine_name,
               heap->data[i].expiry_date,
               heap->data[i].quantity);
    }
}