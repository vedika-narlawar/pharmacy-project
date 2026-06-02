#ifndef SORT_SEARCH_H
#define SORT_SEARCH_H

typedef struct SortableMedicine {
    char batch_id[20];
    char name[50];
    int quantity;
    char expiry_date[11];
} SortableMedicine;

// Merge Sort
void merge(SortableMedicine arr[], int left, int mid, int right, int sort_by);
void merge_sort(SortableMedicine arr[], int left, int right, int sort_by);

// Quick Sort
int partition(SortableMedicine arr[], int low, int high, int sort_by);
void quick_sort(SortableMedicine arr[], int low, int high, int sort_by);

// Binary Search
int binary_search_by_batch(SortableMedicine arr[], int size, const char* batch_id);
int binary_search_by_name(SortableMedicine arr[], int size, const char* name);

// Helper functions
int compare_medicines(SortableMedicine a, SortableMedicine b, int sort_by);
void display_sorted_medicines(SortableMedicine arr[], int size);

// Sort options
#define SORT_BY_BATCH_ID 1
#define SORT_BY_NAME 2
#define SORT_BY_QUANTITY 3
#define SORT_BY_EXPIRY 4

#endif