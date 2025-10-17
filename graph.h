#ifndef GRAPH_H
#define GRAPH_H

#include "error_codes.h"

typedef struct Edge Edge;
typedef struct Node Node;
typedef struct Graph Graph;

struct Edge {
    int rating;
    Node *to;
};

struct Node {
    char *name;
    Edge **edges;
    int edge_count;
};

struct Graph {
    Node **nodes;
    int node_count;
};

Graph *create_graph();
void graph_free(Graph *g);
Err graph_add_vert(Graph *g, const char *name);
Err graph_add_edge(Graph *g, const char* from_n, const char* to_n, int rating);
void print_graph(Graph *g);
Err graph_remove_vertex(Graph *g, const char *name);
Err graph_remove_edge(Graph *g, const char *from_name, const char *to_name);
Err graph_modify_vertex(Graph *g, const char *old_name, const char *new_name);
Err graph_modify_edge(Graph *g, const char *from_name, const char *to_name, int new_rating);
Err find_friends(Graph *graph, const char *start_name, int max_depth);
Err find_shortest_path(Graph *graph, const char *start_name, const char *end_name);
Graph **graph_find_scc(Graph *g, int *count_out);

#endif

