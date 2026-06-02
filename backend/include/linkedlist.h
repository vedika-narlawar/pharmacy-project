#ifndef LINKEDLIST_H
#define LINKEDLIST_H

typedef struct Transaction {
    char id[20];
    char type[20]; // ADD, DISPENSE, UPDATE, DELETE
    char medicine[50];
    int quantity;
    char timestamp[30];
    struct Transaction* next;
} Transaction;

typedef struct LinkedList {
    Transaction* head;
    int count;
} LinkedList;

// Function declarations
void list_init(LinkedList* list);
void list_insert(LinkedList* list, const char* id, const char* type, 
                const char* medicine, int quantity, const char* timestamp);
void list_delete(LinkedList* list, const char* id);
Transaction* list_search(LinkedList* list, const char* id);
void list_display(LinkedList* list);
void list_clear(LinkedList* list);
int list_count(LinkedList* list);

#endif