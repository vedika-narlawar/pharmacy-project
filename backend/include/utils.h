#ifndef UTILS_H
#define UTILS_H

#include "hashmap.h"
#include "priority_queue.h"
#include "linkedlist.h"
#include "graph.h"
#include "stack.h"

// Date and Time utilities
void get_current_timestamp(char* buffer, int size);
int is_valid_date(const char* date);
int is_date_expired(const char* expiry_date);
int days_until_expiry(const char* expiry_date);

// JSON I/O functions
int save_stock_to_json(HashMap* map, const char* filename);
int load_stock_from_json(HashMap* map, const char* filename);
int save_prescriptions_to_json(PriorityQueue* pq, const char* filename);
int load_prescriptions_from_json(PriorityQueue* pq, const char* filename);
int save_transactions_to_json(LinkedList* list, const char* filename);
int load_transactions_from_json(LinkedList* list, const char* filename);
int save_graph_to_json(Graph* g, const char* filename);
int load_graph_from_json(Graph* g, const char* filename);
int save_undo_stack_to_json(Stack* s, const char* filename);
int load_undo_stack_from_json(Stack* s, const char* filename);

// String utilities
void trim_whitespace(char* str);
void generate_id(char* buffer, const char* prefix);

// File utilities
int file_exists(const char* filename);
void create_data_directory();

#endif