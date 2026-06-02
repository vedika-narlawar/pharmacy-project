#ifndef GRAPH_H
#define GRAPH_H

#define MAX_NODES 50
#define INF 9999

typedef struct Graph {
    int adj_matrix[MAX_NODES][MAX_NODES];
    char room_names[MAX_NODES][30];
    int num_nodes;
} Graph;

typedef struct PathResult {
    int distance;
    int path[MAX_NODES];
    int path_length;
} PathResult;

// Function declarations
void graph_init(Graph* g);
int graph_add_node(Graph* g, const char* room_name);
int graph_find_node(Graph* g, const char* room_name);
void graph_add_edge(Graph* g, const char* from_room, const char* to_room, int weight);
PathResult dijkstra_shortest_path(Graph* g, const char* start_room, const char* end_room);
void graph_display(Graph* g);

#endif