#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/linkedlist.h"

void list_init(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void list_insert(LinkedList* list, const char* id, const char* type, 
                const char* medicine, int quantity, const char* timestamp) {
    Transaction* new_node = (Transaction*)malloc(sizeof(Transaction));
    if (!new_node) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    strcpy(new_node->id, id);
    strcpy(new_node->type, type);
    strcpy(new_node->medicine, medicine);
    new_node->quantity = quantity;
    strcpy(new_node->timestamp, timestamp);
    new_node->next = list->head;
    list->head = new_node;
    list->count++;
}

void list_delete(LinkedList* list, const char* id) {
    Transaction* current = list->head;
    Transaction* prev = NULL;
    
    while (current != NULL) {
        if (strcmp(current->id, id) == 0) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            list->count--;
            return;
        }
        prev = current;
        current = current->next;
    }
}

Transaction* list_search(LinkedList* list, const char* id) {
    Transaction* current = list->head;
    while (current != NULL) {
        if (strcmp(current->id, id) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void list_display(LinkedList* list) {
    if (list->head == NULL) {
        printf("No transactions recorded.\n");
        return;
    }
    
    printf("\n=== TRANSACTION LOG ===\n");
    printf("%-10s %-12s %-25s %-8s %-20s\n", "ID", "Type", "Medicine", "Qty", "Timestamp");
    printf("--------------------------------------------------------------------------------\n");
    
    Transaction* current = list->head;
    while (current != NULL) {
        printf("%-10s %-12s %-25s %-8d %-20s\n",
               current->id,
               current->type,
               current->medicine,
               current->quantity,
               current->timestamp);
        current = current->next;
    }
    printf("\nTotal Transactions: %d\n", list->count);
}

void list_clear(LinkedList* list) {
    Transaction* current = list->head;
    while (current != NULL) {
        Transaction* temp = current;
        current = current->next;
        free(temp);
    }
    list->head = NULL;
    list->count = 0;
}

int list_count(LinkedList* list) {
    return list->count;
}