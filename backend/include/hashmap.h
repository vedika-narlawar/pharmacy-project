#ifndef HASHMAP_H
#define HASHMAP_H

#define HASHMAP_SIZE 100
#define MAX_BATCH_ID 20
#define MAX_NAME 50

typedef struct Medicine {
    char batch_id[MAX_BATCH_ID];
    char name[MAX_NAME];
    int quantity;
    char expiry_date[11]; // YYYY-MM-DD
    int is_occupied;
} Medicine;

typedef struct HashMap {
    Medicine data[HASHMAP_SIZE];
} HashMap;

// Function declarations
void hashmap_init(HashMap* map);
unsigned int hash_function(const char* key);
int hashmap_put(HashMap* map, const char* batch_id, const char* name, int quantity, const char* expiry_date);
Medicine* hashmap_get(HashMap* map, const char* batch_id);
int hashmap_delete(HashMap* map, const char* batch_id);
int hashmap_update_quantity(HashMap* map, const char* batch_id, int new_quantity);
void hashmap_display(HashMap* map);
int hashmap_count(HashMap* map);

#endif