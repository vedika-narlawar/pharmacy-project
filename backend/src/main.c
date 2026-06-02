#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/hashmap.h"
#include "../include/priority_queue.h"
#include "../include/heap.h"
#include "../include/queue.h"
#include "../include/linkedlist.h"
#include "../include/bst.h"
#include "../include/graph.h"
#include "../include/stack.h"
#include "../include/sort_search.h"
#include "../include/utils.h"

// Global data structures
HashMap stock_map;
PriorityQueue emergency_queue;
MinHeap expiry_heap;
Queue normal_queue;
LinkedList transaction_log;
BST sorted_tree;
Graph delivery_graph;
Stack undo_stack;

void initialize_system() {
    hashmap_init(&stock_map);
    pq_init(&emergency_queue);
    heap_init(&expiry_heap);
    queue_init(&normal_queue);
    list_init(&transaction_log);
    bst_init(&sorted_tree);
    graph_init(&delivery_graph);
    stack_init(&undo_stack);
    
    create_data_directory();
    load_stock_from_json(&stock_map, "data/stock.json");
    load_prescriptions_from_json(&emergency_queue, "data/prescriptions.json");
    load_transactions_from_json(&transaction_log, "data/transactions.json");
    load_graph_from_json(&delivery_graph, "data/delivery_graph.json");
    
    // Rebuild BST and Heap from loaded stock
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        if (stock_map.data[i].is_occupied) {
            bst_insert(&sorted_tree, stock_map.data[i].batch_id, 
                      stock_map.data[i].name, stock_map.data[i].quantity, 
                      stock_map.data[i].expiry_date);
            
            HeapNode node;
            strcpy(node.batch_id, stock_map.data[i].batch_id);
            strcpy(node.medicine_name, stock_map.data[i].name);
            strcpy(node.expiry_date, stock_map.data[i].expiry_date);
            node.quantity = stock_map.data[i].quantity;
            heap_insert(&expiry_heap, node);
        }
    }
}

void save_all_data() {
    save_stock_to_json(&stock_map, "data/stock.json");
    save_prescriptions_to_json(&emergency_queue, "data/prescriptions.json");
    save_transactions_to_json(&transaction_log, "data/transactions.json");
    save_graph_to_json(&delivery_graph, "data/delivery_graph.json");
}

void add_medicine() {
    char batch_id[MAX_BATCH_ID], name[MAX_NAME], expiry[11];
    int quantity;
    
    printf("\n========== ADD NEW MEDICINE ==========\n");
    printf("Batch ID: ");
    scanf("%s", batch_id);
    printf("Medicine Name: ");
    scanf(" %[^\n]", name);
    printf("Quantity: ");
    scanf("%d", &quantity);
    printf("Expiry Date (YYYY-MM-DD): ");
    scanf("%s", expiry);
    
    if (!is_valid_date(expiry)) {
        printf("Invalid date format!\n");
        return;
    }
    
    // Add to HashMap
    if (hashmap_put(&stock_map, batch_id, name, quantity, expiry)) {
        // Add to BST
        bst_insert(&sorted_tree, batch_id, name, quantity, expiry);
        
        // Add to Heap
        HeapNode node;
        strcpy(node.batch_id, batch_id);
        strcpy(node.medicine_name, name);
        strcpy(node.expiry_date, expiry);
        node.quantity = quantity;
        heap_insert(&expiry_heap, node);
        
        // Log transaction
        char timestamp[30], txn_id[20];
        get_current_timestamp(timestamp, sizeof(timestamp));
        generate_id(txn_id, "TXN");
        list_insert(&transaction_log, txn_id, "ADD", name, quantity, timestamp);
        
        // Add to undo stack
        Operation op;
        strcpy(op.type, "ADD");
        strcpy(op.batch_id, batch_id);
        strcpy(op.medicine_name, name);
        op.quantity = quantity;
        strcpy(op.expiry_date, expiry);
        get_current_timestamp(op.timestamp, sizeof(op.timestamp));
        stack_push(&undo_stack, op);
        
        printf("\n>> Medicine added successfully!\n");
        save_all_data();
    }
}

void add_prescription() {
    Prescription prx;
    
    printf("\n========== ADD PRESCRIPTION ==========\n");
    generate_id(prx.id, "PRX");
    printf("Patient Name: ");
    scanf(" %[^\n]", prx.patient_name);
    printf("Medicine Name: ");
    scanf(" %[^\n]", prx.medicine);
    printf("Quantity: ");
    scanf("%d", &prx.quantity);
    printf("Priority (1=Emergency, 2=Urgent, 3=Normal): ");
    scanf("%d", &prx.priority);
    
    get_current_timestamp(prx.timestamp, sizeof(prx.timestamp));
    
    if (prx.priority <= 2) {
        pq_insert(&emergency_queue, prx);
        printf("\n>> Emergency prescription added!\n");
    } else {
        QueueNode qn;
        strcpy(qn.prescription_id, prx.id);
        strcpy(qn.patient_name, prx.patient_name);
        strcpy(qn.medicine, prx.medicine);
        qn.quantity = prx.quantity;
        queue_enqueue(&normal_queue, qn);
        printf("\n>> Normal prescription added to queue!\n");
    }
    
    save_all_data();
}

void process_prescription() {
    printf("\n========== PROCESS PRESCRIPTION ==========\n");
    printf("1. Process Emergency\n");
    printf("2. Process Normal Queue\n");
    printf("Choice: ");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1 && !pq_is_empty(&emergency_queue)) {
        Prescription prx = pq_extract_max(&emergency_queue);
        Medicine* med = hashmap_get(&stock_map, prx.medicine);
        
        if (med && med->quantity >= prx.quantity) {
            med->quantity -= prx.quantity;
            printf("\n>> Dispensed %d units of %s to %s\n", 
                   prx.quantity, prx.medicine, prx.patient_name);
            
            char timestamp[30], txn_id[20];
            get_current_timestamp(timestamp, sizeof(timestamp));
            generate_id(txn_id, "TXN");
            list_insert(&transaction_log, txn_id, "DISPENSE", prx.medicine, prx.quantity, timestamp);
            save_all_data();
        } else {
            printf("\n>> Insufficient stock!\n");
        }
    } else if (choice == 2 && !queue_is_empty(&normal_queue)) {
        QueueNode qn = queue_dequeue(&normal_queue);
        printf("\n>> Processing normal prescription for %s\n", qn.patient_name);
        save_all_data();
    } else {
        printf("\n>> No prescriptions in queue!\n");
    }
}

void view_stock() {
    hashmap_display(&stock_map);
}

void view_prescriptions() {
    printf("\n========== PENDING PRESCRIPTIONS ==========\n");
    pq_display(&emergency_queue);
    queue_display(&normal_queue);
}

void view_transactions() {
    list_display(&transaction_log);
}

void view_sorted_medicines() {
    bst_display(&sorted_tree);
}

void find_shortest_path() {
    char from[30], to[30];
    
    printf("\n========== DELIVERY ROUTE OPTIMIZER ==========\n");
    graph_display(&delivery_graph);
    
    printf("\nFrom Room: ");
    scanf(" %[^\n]", from);
    printf("To Room: ");
    scanf(" %[^\n]", to);
    
    PathResult result = dijkstra_shortest_path(&delivery_graph, from, to);
    
    if (result.distance != INF) {
        printf("\nShortest Distance: %d units\n", result.distance);
        printf("Path: ");
        for (int i = 0; i < result.path_length; i++) {
            printf("%s", delivery_graph.room_names[result.path[i]]);
            if (i < result.path_length - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        printf("No path found!\n");
    }
}

void setup_delivery_graph() {
    printf("\n========== SETUP DELIVERY GRAPH ==========\n");
    printf("1. Add Room\n");
    printf("2. Add Connection\n");
    printf("3. View Graph\n");
    printf("Choice: ");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        char room[30];
        printf("Room Name: ");
        scanf(" %[^\n]", room);
        graph_add_node(&delivery_graph, room);
        printf("\n>> Room added!\n");
        save_all_data();
    } else if (choice == 2) {
        char from[30], to[30];
        int weight;
        printf("From Room: ");
        scanf(" %[^\n]", from);
        printf("To Room: ");
        scanf(" %[^\n]", to);
        printf("Distance: ");
        scanf("%d", &weight);
        graph_add_edge(&delivery_graph, from, to, weight);
        printf("\n>> Connection added!\n");
        save_all_data();
    } else if (choice == 3) {
        graph_display(&delivery_graph);
    }
}

void undo_last_operation() {
    if (stack_is_empty(&undo_stack)) {
        printf("\n>> No operations to undo!\n");
        return;
    }
    
    Operation op = stack_pop(&undo_stack);
    printf("\n>> Undoing operation: %s for %s\n", op.type, op.medicine_name);
    
    if (strcmp(op.type, "ADD") == 0) {
        hashmap_delete(&stock_map, op.batch_id);
        printf(">> Removed %s from stock\n", op.medicine_name);
    }
    
    save_all_data();
}

void display_menu() {
    printf("\n");
    printf("=========================================================\n");
    printf("     SMART HOSPITAL PHARMACY DISPENSER SYSTEM           \n");
    printf("=========================================================\n");
    printf("  1. Add Medicine to Stock                              \n");
    printf("  2. View Stock Inventory                               \n");
    printf("  3. Add Prescription                                   \n");
    printf("  4. View Pending Prescriptions                         \n");
    printf("  5. Process Prescription                               \n");
    printf("  6. View Transaction Log                               \n");
    printf("  7. View Sorted Medicines (BST)                        \n");
    printf("  8. Setup Delivery Graph                               \n");
    printf("  9. Find Shortest Delivery Route                       \n");
    printf(" 10. View Expiry Heap                                   \n");
    printf(" 11. Undo Last Operation                                \n");
    printf("  0. Exit                                               \n");
    printf("=========================================================\n");
    printf("Enter choice: ");
}

int main() {
    printf("\n========================================\n");
    printf("  Initializing Pharmacy System...      \n");
    printf("========================================\n");
    initialize_system();
    printf("\n>> System Ready!\n");
    
    int choice;
    
    while (1) {
        display_menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: add_medicine(); break;
            case 2: view_stock(); break;
            case 3: add_prescription(); break;
            case 4: view_prescriptions(); break;
            case 5: process_prescription(); break;
            case 6: view_transactions(); break;
            case 7: view_sorted_medicines(); break;
            case 8: setup_delivery_graph(); break;
            case 9: find_shortest_path(); break;
            case 10: heap_display(&expiry_heap); break;
            case 11: undo_last_operation(); break;
            case 0:
                printf("\n========================================\n");
                printf("  Saving data and exiting...           \n");
                printf("========================================\n");
                save_all_data();
                printf("\n>> Goodbye!\n\n");
                return 0;
            default:
                printf("\n>> Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}