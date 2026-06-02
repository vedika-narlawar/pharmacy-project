#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "../include/graph.h"

void graph_init(Graph* g) {
    g->num_nodes = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        g->room_names[i][0] = '\0';
        for (int j = 0; j < MAX_NODES; j++) {
            g->adj_matrix[i][j] = (i == j) ? 0 : INF;
        }
    }
}

int graph_add_node(Graph* g, const char* room_name) {
    if (g->num_nodes >= MAX_NODES) {
        printf("Graph is full!\n");
        return -1;
    }
    
    // Check if node already exists
    int existing = graph_find_node(g, room_name);
    if (existing != -1) {
        return existing;
    }
    
    strcpy(g->room_names[g->num_nodes], room_name);
    return g->num_nodes++;
}

int graph_find_node(Graph* g, const char* room_name) {
    for (int i = 0; i < g->num_nodes; i++) {
        if (strcmp(g->room_names[i], room_name) == 0) {
            return i;
        }
    }
    return -1;
}

void graph_add_edge(Graph* g, const char* from_room, const char* to_room, int weight) {
    int from = graph_find_node(g, from_room);
    int to = graph_find_node(g, to_room);
    
    if (from == -1) from = graph_add_node(g, from_room);
    if (to == -1) to = graph_add_node(g, to_room);
    
    if (from != -1 && to != -1) {
        g->adj_matrix[from][to] = weight;
        g->adj_matrix[to][from] = weight; // Undirected graph
    }
}

PathResult dijkstra_shortest_path(Graph* g, const char* start_room, const char* end_room) {
    PathResult result = {0};
    result.distance = INF;
    result.path_length = 0;
    
    int start = graph_find_node(g, start_room);
    int end = graph_find_node(g, end_room);
    
    if (start == -1 || end == -1) {
        printf("Start or end room not found!\n");
        return result;
    }
    
    int dist[MAX_NODES];
    int visited[MAX_NODES];
    int prev[MAX_NODES];
    
    for (int i = 0; i < g->num_nodes; i++) {
        dist[i] = INF;
        visited[i] = 0;
        prev[i] = -1;
    }
    
    dist[start] = 0;
    
    for (int count = 0; count < g->num_nodes - 1; count++) {
        int min_dist = INF;
        int u = -1;
        
        for (int v = 0; v < g->num_nodes; v++) {
            if (!visited[v] && dist[v] < min_dist) {
                min_dist = dist[v];
                u = v;
            }
        }
        
        if (u == -1) break;
        visited[u] = 1;
        
        for (int v = 0; v < g->num_nodes; v++) {
            if (!visited[v] && g->adj_matrix[u][v] != INF &&
                dist[u] + g->adj_matrix[u][v] < dist[v]) {
                dist[v] = dist[u] + g->adj_matrix[u][v];
                prev[v] = u;
            }
        }
    }
    
    result.distance = dist[end];
    
    // Build path
    int path_temp[MAX_NODES];
    int path_count = 0;
    int current = end;
    
    while (current != -1) {
        path_temp[path_count++] = current;
        current = prev[current];
    }
    
    // Reverse path
    for (int i = 0; i < path_count; i++) {
        result.path[i] = path_temp[path_count - 1 - i];
    }
    result.path_length = path_count;
    
    return result;
}

void graph_display(Graph* g) {
    printf("\n=== HOSPITAL DELIVERY GRAPH ===\n");
    printf("Total Rooms: %d\n\n", g->num_nodes);
    
    printf("Rooms:\n");
    for (int i = 0; i < g->num_nodes; i++) {
        printf("%d. %s\n", i + 1, g->room_names[i]);
    }
    
    printf("\nConnections:\n");
    for (int i = 0; i < g->num_nodes; i++) {
        for (int j = i + 1; j < g->num_nodes; j++) {
            if (g->adj_matrix[i][j] != INF) {
                printf("%s <--> %s (Distance: %d)\n", 
                       g->room_names[i], g->room_names[j], g->adj_matrix[i][j]);
            }
        }
    }
}