#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../include/hashmap.h"

void hashmap_init(HashMap* map) {
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        map->data[i].is_occupied = 0;
    }
}

unsigned int hash_function(const char* key) {
    unsigned int hash = 0;
    while (*key) {
        hash = (hash * 31 + *key) % HASHMAP_SIZE;
        key++;
    }
    return hash;
}

int hashmap_put(HashMap* map, const char* batch_id, const char* name, int quantity, const char* expiry_date) {
    unsigned int index = hash_function(batch_id);
    unsigned int original_index = index;
    
    // Linear probing for collision resolution
    while (map->data[index].is_occupied) {
        if (strcmp(map->data[index].batch_id, batch_id) == 0) {
            // Update existing entry
            map->data[index].quantity += quantity;
            return 1;
        }
        index = (index + 1) % HASHMAP_SIZE;
        if (index == original_index) {
            printf("HashMap is full!\n");
            return 0;
        }
    }
    
    // Insert new entry
    strcpy(map->data[index].batch_id, batch_id);
    strcpy(map->data[index].name, name);
    map->data[index].quantity = quantity;
    strcpy(map->data[index].expiry_date, expiry_date);
    map->data[index].is_occupied = 1;
    return 1;
}

Medicine* hashmap_get(HashMap* map, const char* batch_id) {
    unsigned int index = hash_function(batch_id);
    unsigned int original_index = index;
    
    while (map->data[index].is_occupied) {
        if (strcmp(map->data[index].batch_id, batch_id) == 0) {
            return &map->data[index];
        }
        index = (index + 1) % HASHMAP_SIZE;
        if (index == original_index) break;
    }
    return NULL;
}

int hashmap_delete(HashMap* map, const char* batch_id) {
    unsigned int index = hash_function(batch_id);
    unsigned int original_index = index;
    
    while (map->data[index].is_occupied) {
        if (strcmp(map->data[index].batch_id, batch_id) == 0) {
            map->data[index].is_occupied = 0;
            return 1;
        }
        index = (index + 1) % HASHMAP_SIZE;
        if (index == original_index) break;
    }
    return 0;
}

int hashmap_update_quantity(HashMap* map, const char* batch_id, int new_quantity) {
    Medicine* med = hashmap_get(map, batch_id);
    if (med) {
        med->quantity = new_quantity;
        return 1;
    }
    return 0;
}

void hashmap_display(HashMap* map) {
    printf("\n=== STOCK INVENTORY ===\n");
    printf("%-15s %-25s %-10s %-12s\n", "Batch ID", "Medicine Name", "Quantity", "Expiry Date");
    printf("--------------------------------------------------------------------\n");
    
    int count = 0;
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        if (map->data[i].is_occupied) {
            printf("%-15s %-25s %-10d %-12s\n", 
                   map->data[i].batch_id,
                   map->data[i].name,
                   map->data[i].quantity,
                   map->data[i].expiry_date);
            count++;
        }
    }
    printf("\nTotal Medicines: %d\n", count);
}

int hashmap_count(HashMap* map) {
    int count = 0;
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        if (map->data[i].is_occupied) {
            count++;
        }
    }
    return count;
}