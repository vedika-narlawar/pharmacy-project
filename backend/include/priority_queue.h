#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#define MAX_PQ_SIZE 100
#define MAX_PATIENT_NAME 50
#define MAX_MEDICINE_NAME 50

typedef struct Prescription {
    char id[20];
    char patient_name[MAX_PATIENT_NAME];
    char medicine[MAX_MEDICINE_NAME];
    int quantity;
    int priority; // 1 = Emergency, 2 = Urgent, 3 = Normal
    char timestamp[30];
} Prescription;

typedef struct PriorityQueue {
    Prescription data[MAX_PQ_SIZE];
    int size;
} PriorityQueue;

// Function declarations
void pq_init(PriorityQueue* pq);
int pq_is_empty(PriorityQueue* pq);
int pq_is_full(PriorityQueue* pq);
int pq_insert(PriorityQueue* pq, Prescription prescription);
Prescription pq_extract_max(PriorityQueue* pq);
Prescription* pq_peek(PriorityQueue* pq);
void pq_display(PriorityQueue* pq);

#endif