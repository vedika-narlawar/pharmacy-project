#include <stdio.h>
#include <string.h>
#include "../include/queue.h"

void queue_init(Queue* q) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

int queue_is_empty(Queue* q) {
    return q->size == 0;
}

int queue_is_full(Queue* q) {
    return q->size >= MAX_QUEUE_SIZE;
}

int queue_enqueue(Queue* q, QueueNode node) {
    if (queue_is_full(q)) {
        printf("Queue is full!\n");
        return 0;
    }
    
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->data[q->rear] = node;
    q->size++;
    return 1;
}

QueueNode queue_dequeue(Queue* q) {
    QueueNode empty = {0};
    
    if (queue_is_empty(q)) {
        printf("Queue is empty!\n");
        return empty;
    }
    
    QueueNode node = q->data[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    q->size--;
    return node;
}

QueueNode* queue_peek(Queue* q) {
    if (queue_is_empty(q)) {
        return NULL;
    }
    return &q->data[q->front];
}

void queue_display(Queue* q) {
    if (queue_is_empty(q)) {
        printf("Queue is empty.\n");
        return;
    }
    
    printf("\n=== NORMAL PRESCRIPTION QUEUE ===\n");
    printf("%-10s %-20s %-20s %-8s\n", "ID", "Patient", "Medicine", "Quantity");
    printf("------------------------------------------------------------\n");
    
    int index = q->front;
    for (int i = 0; i < q->size; i++) {
        printf("%-10s %-20s %-20s %-8d\n",
               q->data[index].prescription_id,
               q->data[index].patient_name,
               q->data[index].medicine,
               q->data[index].quantity);
        index = (index + 1) % MAX_QUEUE_SIZE;
    }
    printf("\nTotal in Queue: %d\n", q->size);
}