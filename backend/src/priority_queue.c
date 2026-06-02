#include <stdio.h>
#include <string.h>
#include "../include/priority_queue.h"

void pq_init(PriorityQueue* pq) {
    pq->size = 0;
}

int pq_is_empty(PriorityQueue* pq) {
    return pq->size == 0;
}

int pq_is_full(PriorityQueue* pq) {
    return pq->size >= MAX_PQ_SIZE;
}

int pq_insert(PriorityQueue* pq, Prescription prescription) {
    if (pq_is_full(pq)) {
        printf("Priority Queue is full!\n");
        return 0;
    }
    
    // Insert at the end and shift up based on priority
    int i = pq->size;
    while (i > 0 && pq->data[i - 1].priority > prescription.priority) {
        pq->data[i] = pq->data[i - 1];
        i--;
    }
    
    pq->data[i] = prescription;
    pq->size++;
    return 1;
}

Prescription pq_extract_max(PriorityQueue* pq) {
    Prescription empty = {0};
    
    if (pq_is_empty(pq)) {
        printf("Priority Queue is empty!\n");
        return empty;
    }
    
    // The first element has highest priority (lowest number)
    Prescription max = pq->data[0];
    
    // Shift all elements left
    for (int i = 0; i < pq->size - 1; i++) {
        pq->data[i] = pq->data[i + 1];
    }
    pq->size--;
    
    return max;
}

Prescription* pq_peek(PriorityQueue* pq) {
    if (pq_is_empty(pq)) {
        return NULL;
    }
    return &pq->data[0];
}

void pq_display(PriorityQueue* pq) {
    if (pq_is_empty(pq)) {
        printf("No pending prescriptions.\n");
        return;
    }
    
    printf("\n=== PRESCRIPTION QUEUE ===\n");
    printf("%-10s %-20s %-20s %-8s %-10s\n", "ID", "Patient", "Medicine", "Qty", "Priority");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < pq->size; i++) {
        const char* priority_str;
        switch(pq->data[i].priority) {
            case 1: priority_str = "EMERGENCY"; break;
            case 2: priority_str = "URGENT"; break;
            default: priority_str = "NORMAL"; break;
        }
        
        printf("%-10s %-20s %-20s %-8d %-10s\n",
               pq->data[i].id,
               pq->data[i].patient_name,
               pq->data[i].medicine,
               pq->data[i].quantity,
               priority_str);
    }
    printf("\nTotal Pending: %d\n", pq->size);
}