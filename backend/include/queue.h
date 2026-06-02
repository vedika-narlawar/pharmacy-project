#ifndef QUEUE_H
#define QUEUE_H

#define MAX_QUEUE_SIZE 100

typedef struct QueueNode {
    char prescription_id[20];
    char patient_name[50];
    char medicine[50];
    int quantity;
} QueueNode;

typedef struct Queue {
    QueueNode data[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int size;
} Queue;

// Function declarations
void queue_init(Queue* q);
int queue_is_empty(Queue* q);
int queue_is_full(Queue* q);
int queue_enqueue(Queue* q, QueueNode node);
QueueNode queue_dequeue(Queue* q);
QueueNode* queue_peek(Queue* q);
void queue_display(Queue* q);

#endif