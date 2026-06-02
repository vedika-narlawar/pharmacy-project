#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include "../include/utils.h"

void get_current_timestamp(char* buffer, int size) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

int is_valid_date(const char* date) {
    if (strlen(date) != 10) return 0;
    if (date[4] != '-' || date[7] != '-') return 0;
    return 1;
}

int is_date_expired(const char* expiry_date) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char current_date[11];
    strftime(current_date, sizeof(current_date), "%Y-%m-%d", t);
    
    return strcmp(expiry_date, current_date) < 0;
}

int days_until_expiry(const char* expiry_date) {
    time_t now = time(NULL);
    struct tm exp_tm = {0};
    
    sscanf(expiry_date, "%d-%d-%d", &exp_tm.tm_year, &exp_tm.tm_mon, &exp_tm.tm_mday);
    exp_tm.tm_year -= 1900;
    exp_tm.tm_mon -= 1;
    
    time_t exp_time = mktime(&exp_tm);
    double diff = difftime(exp_time, now);
    
    return (int)(diff / (60 * 60 * 24));
}

void trim_whitespace(char* str) {
    char* end;
    while(*str == ' ') str++;
    if(*str == 0) return;
    end = str + strlen(str) - 1;
    while(end > str && *end == ' ') end--;
    *(end + 1) = 0;
}

void generate_id(char* buffer, const char* prefix) {
    static int counter = 1;
    sprintf(buffer, "%s%04d", prefix, counter++);
}

int file_exists(const char* filename) {
    struct stat buffer;
    return (stat(filename, &buffer) == 0);
}

void create_data_directory() {
    #ifdef _WIN32
        system("if not exist data mkdir data");
    #else
        system("mkdir -p data");
    #endif
}

// Simplified JSON save/load (basic implementation)
int save_stock_to_json(HashMap* map, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return 0;
    
    fprintf(fp, "{\n  \"medicines\": [\n");
    int first = 1;
    
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        if (map->data[i].is_occupied) {
            if (!first) fprintf(fp, ",\n");
            fprintf(fp, "    {\n");
            fprintf(fp, "      \"batch_id\": \"%s\",\n", map->data[i].batch_id);
            fprintf(fp, "      \"name\": \"%s\",\n", map->data[i].name);
            fprintf(fp, "      \"quantity\": %d,\n", map->data[i].quantity);
            fprintf(fp, "      \"expiry_date\": \"%s\"\n", map->data[i].expiry_date);
            fprintf(fp, "    }");
            first = 0;
        }
    }
    
    fprintf(fp, "\n  ]\n}\n");
    fclose(fp);
    return 1;
}

int load_stock_from_json(HashMap* map, const char* filename) {
    if (!file_exists(filename)) return 0;
    
    FILE* fp = fopen(filename, "r");
    if (!fp) return 0;
    
    char line[512];
    char batch_id[MAX_BATCH_ID] = {0};
    char name[MAX_NAME] = {0};
    int quantity = 0;
    char expiry[11] = {0};
    
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "\"batch_id\"")) {
            sscanf(line, "      \"batch_id\": \"%[^\"]\"", batch_id);
        } else if (strstr(line, "\"name\"")) {
            sscanf(line, "      \"name\": \"%[^\"]\"", name);
        } else if (strstr(line, "\"quantity\"")) {
            sscanf(line, "      \"quantity\": %d", &quantity);
        } else if (strstr(line, "\"expiry_date\"")) {
            sscanf(line, "      \"expiry_date\": \"%[^\"]\"", expiry);
            if (strlen(batch_id) > 0) {
                hashmap_put(map, batch_id, name, quantity, expiry);
                batch_id[0] = '\0';
            }
        }
    }
    
    fclose(fp);
    return 1;
}

int save_prescriptions_to_json(PriorityQueue* pq, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return 0;
    
    fprintf(fp, "{\n  \"prescriptions\": [\n");
    
    for (int i = 0; i < pq->size; i++) {
        if (i > 0) fprintf(fp, ",\n");
        fprintf(fp, "    {\n");
        fprintf(fp, "      \"id\": \"%s\",\n", pq->data[i].id);
        fprintf(fp, "      \"patient_name\": \"%s\",\n", pq->data[i].patient_name);
        fprintf(fp, "      \"medicine\": \"%s\",\n", pq->data[i].medicine);
        fprintf(fp, "      \"quantity\": %d,\n", pq->data[i].quantity);
        fprintf(fp, "      \"priority\": %d,\n", pq->data[i].priority);
        fprintf(fp, "      \"timestamp\": \"%s\"\n", pq->data[i].timestamp);
        fprintf(fp, "    }");
    }
    
    fprintf(fp, "\n  ]\n}\n");
    fclose(fp);
    return 1;
}

int load_prescriptions_from_json(PriorityQueue* pq, const char* filename) {
    if (!file_exists(filename)) return 0;
    return 1; // Simplified - implement full parsing if needed
}

int save_transactions_to_json(LinkedList* list, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return 0;
    
    fprintf(fp, "{\n  \"transactions\": [\n");
    
    Transaction* current = list->head;
    int first = 1;
    
    while (current != NULL) {
        if (!first) fprintf(fp, ",\n");
        fprintf(fp, "    {\n");
        fprintf(fp, "      \"id\": \"%s\",\n", current->id);
        fprintf(fp, "      \"type\": \"%s\",\n", current->type);
        fprintf(fp, "      \"medicine\": \"%s\",\n", current->medicine);
        fprintf(fp, "      \"quantity\": %d,\n", current->quantity);
        fprintf(fp, "      \"timestamp\": \"%s\"\n", current->timestamp);
        fprintf(fp, "    }");
        current = current->next;
        first = 0;
    }
    
    fprintf(fp, "\n  ]\n}\n");
    fclose(fp);
    return 1;
}

int load_transactions_from_json(LinkedList* list, const char* filename) {
    if (!file_exists(filename)) return 0;
    return 1;
}

int save_graph_to_json(Graph* g, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return 0;
    
    fprintf(fp, "{\n  \"rooms\": [\n");
    for (int i = 0; i < g->num_nodes; i++) {
        if (i > 0) fprintf(fp, ",\n");
        fprintf(fp, "    \"%s\"", g->room_names[i]);
    }
    fprintf(fp, "\n  ],\n  \"connections\": [\n");
    
    int first = 1;
    for (int i = 0; i < g->num_nodes; i++) {
        for (int j = i + 1; j < g->num_nodes; j++) {
            if (g->adj_matrix[i][j] != INF) {
                if (!first) fprintf(fp, ",\n");
                fprintf(fp, "    {\"from\": \"%s\", \"to\": \"%s\", \"weight\": %d}", 
                        g->room_names[i], g->room_names[j], g->adj_matrix[i][j]);
                first = 0;
            }
        }
    }
    
    fprintf(fp, "\n  ]\n}\n");
    fclose(fp);
    return 1;
}

int load_graph_from_json(Graph* g, const char* filename) {
    if (!file_exists(filename)) return 0;
    return 1;
}

int save_undo_stack_to_json(Stack* s, const char* filename) {
    return 1; // Simplified
}

int load_undo_stack_from_json(Stack* s, const char* filename) {
    return 1; // Simplified
}