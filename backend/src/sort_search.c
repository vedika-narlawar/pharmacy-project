#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/sort_search.h"

int compare_medicines(SortableMedicine a, SortableMedicine b, int sort_by) {
    switch(sort_by) {
        case SORT_BY_BATCH_ID:
            return strcmp(a.batch_id, b.batch_id);
        case SORT_BY_NAME:
            return strcmp(a.name, b.name);
        case SORT_BY_QUANTITY:
            return a.quantity - b.quantity;
        case SORT_BY_EXPIRY:
            return strcmp(a.expiry_date, b.expiry_date);
        default:
            return 0;
    }
}

void merge(SortableMedicine arr[], int left, int mid, int right, int sort_by) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    SortableMedicine* L = (SortableMedicine*)malloc(n1 * sizeof(SortableMedicine));
    SortableMedicine* R = (SortableMedicine*)malloc(n2 * sizeof(SortableMedicine));
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (compare_medicines(L[i], R[j], sort_by) <= 0) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    
    free(L);
    free(R);
}

void merge_sort(SortableMedicine arr[], int left, int right, int sort_by) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid, sort_by);
        merge_sort(arr, mid + 1, right, sort_by);
        merge(arr, left, mid, right, sort_by);
    }
}

int partition(SortableMedicine arr[], int low, int high, int sort_by) {
    SortableMedicine pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (compare_medicines(arr[j], pivot, sort_by) < 0) {
            i++;
            SortableMedicine temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    SortableMedicine temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;
}

void quick_sort(SortableMedicine arr[], int low, int high, int sort_by) {
    if (low < high) {
        int pi = partition(arr, low, high, sort_by);
        quick_sort(arr, low, pi - 1, sort_by);
        quick_sort(arr, pi + 1, high, sort_by);
    }
}

int binary_search_by_batch(SortableMedicine arr[], int size, const char* batch_id) {
    int left = 0, right = size - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(arr[mid].batch_id, batch_id);
        
        if (cmp == 0) return mid;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    
    return -1;
}

int binary_search_by_name(SortableMedicine arr[], int size, const char* name) {
    int left = 0, right = size - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(arr[mid].name, name);
        
        if (cmp == 0) return mid;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    
    return -1;
}

void display_sorted_medicines(SortableMedicine arr[], int size) {
    printf("\n=== SORTED MEDICINES ===\n");
    printf("%-15s %-25s %-10s %-12s\n", "Batch ID", "Medicine", "Quantity", "Expiry");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < size; i++) {
        printf("%-15s %-25s %-10d %-12s\n",
               arr[i].batch_id,
               arr[i].name,
               arr[i].quantity,
               arr[i].expiry_date);
    }
}