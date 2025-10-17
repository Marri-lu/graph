#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "error_codes.h"
#include "input.h"
#include "graph.h"
#include "queue.h"
#include <readline/readline.h>
#include <graphviz/gvc.h>

void graph_free(Graph *g) {
    if (!g) return;

    for (int i = 0; i < g->node_count; i++) {
        Node *node = g->nodes[i];
        
        for (int j = 0; j < node->edge_count; j++) {
            free(node->edges[j]);
        }
        free(node->edges);
        free(node->name); 
        free(node);
    }
    free(g->nodes);
    free(g);
}

Err graph_add_edge(Graph *g, const char* from_n, const char* to_n, int rating) {
    if (!g || !from_n || !to_n) return ERR_EMPTY_GRAPH;
    
    if (strcmp(from_n, to_n) == 0) {
        printf("From and to are simular\n");
        return ERR_FROM_TO;
    }
    Node *from = NULL;
    Node *to = NULL;

    for (int i = 0; i < g->node_count; i++) {
        if (strcmp(g->nodes[i]->name, from_n) == 0) {
            from = g->nodes[i];
        }        
        if (strcmp(g->nodes[i]->name, to_n) == 0) {
            to = g->nodes[i];
        }
    }
    if (!to || !from) {
        printf("From or to not in graph\n");
        return ERR_NO_NODE;
    }
    
    for (int i = 0; i < from->edge_count; i++) {
        if (from->edges[i]->to == to) {
            return ERR_EDGE_IS_EXISTS;
        }
    }

    Edge *new_edge = malloc(sizeof(Edge));
    new_edge->rating = rating;
    new_edge->to = to;

    from->edges = realloc(from->edges, (from->edge_count + 1) * sizeof(Edge*));
    from->edges[from->edge_count] = new_edge;
    from->edge_count++;
    return ERR_OK;
}

Graph *create_graph() {
    Graph *g = malloc(sizeof(Graph));
    if (!g) return NULL;
    g->nodes = NULL;
    g->node_count = 0;
    return g;
}

Err graph_add_vert(Graph *g, const char *name) {
    if (!g) return ERR_EMPTY_GRAPH;

    for (int i = 0; i < g->node_count; i++) {
        if (strcmp(g->nodes[i]->name, name) == 0) {
            printf("Person is alreaady exists\n");
            return ERR_NAME_EXIST;
        }
    }
    
    Node *new_node = malloc(sizeof(Node));
    new_node->name = strdup(name);
    new_node->edges = NULL;
    new_node->edge_count =0;

    g->nodes = realloc(g->nodes, sizeof(Node *) * (g->node_count +  1));
    g->nodes[g->node_count] = new_node;
    g->node_count++;
    return ERR_OK;
}

void print_graph(Graph *g) {
    if (!g) return;

    for (int i = 0; i < g->node_count; i++) {
        printf("%s знает:\n", g->nodes[i]->name);
        
        if (g->nodes[i]->edges) {
            for (int j = 0; j < g->nodes[i]->edge_count; j++) {
                printf("  → %s (оценка: %d)\n",
                       g->nodes[i]->edges[j]->to->name,
                       g->nodes[i]->edges[j]->rating);
            }
        }
    }
}

Err graph_remove_vertex(Graph *g, const char *name) {
    if (!g || !name) return ERR_INVALID_ARG;

    int vertex_index = -1;
    Node *vertex_to_remove = NULL;
    
    for (int i = 0; i < g->node_count; i++) {
        if (strcmp(g->nodes[i]->name, name) == 0) {
            vertex_index = i;
            vertex_to_remove = g->nodes[i];
            break;
        }
    }
    
    if (!vertex_to_remove) return ERR_NO_NODE;

    for (int i = 0; i < g->node_count; i++) {
        Node *current = g->nodes[i];
        int edges_remaining = 0;
        
        for (int j = 0; j < current->edge_count; j++) {
            if (current->edges[j]->to != vertex_to_remove) {
                if (edges_remaining != j) {
                    current->edges[edges_remaining] = current->edges[j];
                }
                edges_remaining++;
            } else {
                free(current->edges[j]);
            }
        }
        
        current->edge_count = edges_remaining;
    }

    for (int i = 0; i < vertex_to_remove->edge_count; i++) {
        free(vertex_to_remove->edges[i]);
    }
    free(vertex_to_remove->edges);
    free(vertex_to_remove->name);
    free(vertex_to_remove);

    for (int i = vertex_index; i < g->node_count - 1; i++) {
        g->nodes[i] = g->nodes[i + 1];
    }
    g->node_count--;
    g->nodes = realloc(g->nodes, g->node_count * sizeof(Node*));

    return ERR_OK;
}

Err graph_remove_edge(Graph *g, const char *from_name, const char *to_name) {
    if (!g || !from_name || !to_name) return ERR_INVALID_ARG;

    Node *from_vertex = NULL;
    for (int i = 0; i < g->node_count; i++) {
        if (strcmp(g->nodes[i]->name, from_name) == 0) {
            from_vertex = g->nodes[i];
            break;
        }
    }
    if (!from_vertex) return ERR_NO_NODE;

    int edge_index = -1;
    for (int i = 0; i < from_vertex->edge_count; i++) {
        if (strcmp(from_vertex->edges[i]->to->name, to_name) == 0) {
            edge_index = i;
            break;
        }
    }
    if (edge_index == -1) return ERR_NO_NODE;

    free(from_vertex->edges[edge_index]);

    for (int i = edge_index; i < from_vertex->edge_count - 1; i++) {
        from_vertex->edges[i] = from_vertex->edges[i + 1];
    }
    from_vertex->edge_count--;

    if (from_vertex->edge_count > 0) {
        from_vertex->edges = realloc(from_vertex->edges, from_vertex->edge_count * sizeof(Edge*));
    } else {
        free(from_vertex->edges);
        from_vertex->edges = NULL;
    }
    return ERR_OK;
}

Err graph_modify_vertex(Graph *g, const char *old_name, const char *new_name) {
    if (!g || !old_name || !new_name) return ERR_INVALID_ARG;

    for (int i = 0; i < g->node_count; i++) {
        if (strcmp(g->nodes[i]->name, new_name) == 0) {
            return ERR_NAME_EXIST;
        }
    }

    Node *target = NULL;
    for (int i = 0; i < g->node_count; i++) {
        if (strcmp(g->nodes[i]->name, old_name) == 0) {
            target = g->nodes[i];
            break;
        }
    }

    if (!target) return ERR_NO_NODE;

    free(target->name);
    target->name = strdup(new_name);
    if (!target->name) return ERR_MEM;

    return ERR_OK;
}

Err graph_modify_edge(Graph *g, const char *from_name, const char *to_name, int new_rating) {
    if (!g || !from_name || !to_name) return ERR_INVALID_ARG;
    
    Node *from = NULL;
    for (int i = 0; i < g->node_count; i++) {
        if (strcmp(g->nodes[i]->name, from_name) == 0) {
            from = g->nodes[i];
            break;
        }
    }
    if (!from) return ERR_EDGE_NOT_FOUND;
    
    Edge *target_edge = NULL;
    for (int i = 0; i < from->edge_count; i++) {
        if (strcmp(from->edges[i]->to->name, to_name) == 0) {
            target_edge = from->edges[i];
            break;
        }
    }
    
    if (!target_edge) return ERR_EDGE_NOT_FOUND;
    
    target_edge->rating = new_rating;
    
    return ERR_OK;
}

Node *find_node(Graph *g, const char *name) {
    for (int i = 0; i < g->node_count; i++) {
        if (strcmp(g->nodes[i]->name, name) == 0) {
            return g->nodes[i];
        }
    }
    return NULL;
}

int get_node_index(Graph *g, Node *node) {
    for (int i = 0; i < g->node_count; i++) {
        if (g->nodes[i] == node) {
            return i;
        }
    }
    return -1;
}

Err bfs(Graph *graph, Node *start, Node *end, int max_depth, Node **visited, int *visited_count, Node **prev, bool *found) {
    Queue *q = NULL;
    Err err = create_queue(&q);
    if (err) return err;

    push(q, start, 0);
    visited[(*visited_count)++] = start;
    if (prev) {
        for (int i = 0; i < graph->node_count; i++) {
            prev[i] = NULL;
        }
    }

    while (!is_empty(q)) {
        Node *current;
        int level;
        if (pop(q, &current, &level)) break;

        if (max_depth != -1 && level > max_depth) continue;

        if (end && current == end) {
            if (found) *found = true;
            break;
        }

        for (int i = 0; i < current->edge_count; i++) {
            Edge *edge = current->edges[i];
            if (edge->rating <= 0) continue;

            Node *neighbor = edge->to;
            bool already_visited = false;
            for (int j = 0; j < *visited_count; j++) {
                if (visited[j] == neighbor) {
                    already_visited = true;
                    break;
                }
            }

            if (!already_visited) {
                visited[(*visited_count)++] = neighbor;
                push(q, neighbor, level + 1);
                if (prev) {
                    int idx = get_node_index(graph, neighbor);
                    prev[idx] = current;
                }
            }
        }
    }

    free(q);
    return ERR_OK;
}

Err find_friends(Graph *graph, const char *start_name, int max_depth) {
    if (!graph) return ERR_EMPTY_GRAPH;

    Node *start = find_node(graph, start_name);
    if (!start) return ERR_NO_NODE;

    Node **visited = malloc(sizeof(Node *) * graph->node_count);
    if (!visited) return ERR_MEM;
    int visited_count = 0;

    Err err = bfs(graph, start, NULL, max_depth, visited, &visited_count, NULL, NULL);
    if (err) return err;

    for (int i = 1; i < visited_count; i++) {
        printf("Знаком: %s\n", visited[i]->name);
    }

    free(visited);
    return ERR_OK;
}

Err find_shortest_path(Graph *graph, const char *start_name, const char *end_name) {
    if (!graph) return ERR_EMPTY_GRAPH;

    Node *start = find_node(graph, start_name);
    Node *end = find_node(graph, end_name);
    if (!start || !end) return ERR_NO_NODE;

    Node **visited = malloc(sizeof(Node *) * graph->node_count);
    Node **prev = malloc(sizeof(Node *) * graph->node_count);
    if (!visited || !prev) return ERR_MEM;
    int visited_count = 0;
    bool found = false;

    Err err = bfs(graph, start, end, -1, visited, &visited_count, prev, &found);
    if (err) return err;

    if (!found) {
        printf("Путь не найден.\n");
    } else {
        Node **path = malloc(sizeof(Node *) * graph->node_count);
        if (!path) {
            free(visited);
            free(prev);
            return ERR_MEM;
        }
        int path_len = 0;
        for (Node *v = end; v != NULL; v = prev[get_node_index(graph, v)]) {
            path[path_len++] = v;
        }

        printf("Кратчайшая цепочка (%d шагов):\n", path_len - 1);
        for (int i = path_len - 1; i >= 0; i--) {
            printf("%s", path[i]->name);
            if (i > 0) printf(" -> ");
        }
        printf("\n");
        free(path);
    }
    
    free(visited);
    free(prev);
    return ERR_OK;
}

Graph *invert_graph(Graph *original) {
    if (!original) return NULL;

    Graph *rev = create_graph();
    if (!rev) return NULL;

    for (int i = 0; i < original->node_count; i++) {
        graph_add_vert(rev, original->nodes[i]->name);
    }

    for (int i = 0; i < original->node_count; i++) {
        Node *from = original->nodes[i];
        for (int j = 0; j < from->edge_count; j++) {
            Edge *e = from->edges[j];
            if (e->rating <= 0) continue;

            graph_add_edge(rev, e->to->name, from->name, e->rating);
        }
    }
    return rev;
}

Graph *copy_subgraph(Graph *original, Node **nodes, int node_count) {
    Graph *sub = create_graph();
    if (!sub) return NULL;

    for (int i = 0; i < node_count; i++) {
        graph_add_vert(sub, nodes[i]->name);
    }

    for (int i = 0; i < node_count; i++) {
        Node *orig = nodes[i];

        for (int j = 0; j < orig->edge_count; j++) {
            Edge *e = orig->edges[j];
            if (e->rating <= 0) continue;

            for (int k = 0; k < node_count; k++) {
                if (e->to == nodes[k]) {
                    graph_add_edge(sub, orig->name, e->to->name, e->rating);
                    break;
                }
            }
        }
    }
    return sub;
}

Graph **graph_find_scc(Graph *graph, int *count_out) {
    if (!graph || !graph->nodes) return NULL;

    bool *visited = calloc(graph->node_count, sizeof(bool));
    if (!visited) return NULL;
    for (int i = 0; i < graph->node_count; i++) {
        visited[i] = false;
    }

    Graph *rev = invert_graph(graph);
    if (!rev) {
        free(visited);
        return NULL;
    }

    Graph **components = malloc(sizeof(Graph *) * graph->node_count);
    if (!components) {
        free(visited);
        return NULL;
    }

    int component_count = 0;

    for (int i = 0; i < graph->node_count; i++) {
        if (visited[i]) continue;

        Node *start = graph->nodes[i];

        Node **forward = malloc(sizeof(Node *) * graph->node_count);
        Node **backward = malloc(sizeof(Node *) * graph->node_count);
        Node **component_nodes = malloc(sizeof(Node *) * graph->node_count);
        if (!forward || !backward || !component_nodes) {
            free(forward); 
            free(backward); 
            free(component_nodes);
            free(visited); 
            free(components);
            graph_free(rev);
            free(rev);
            return NULL;
        }

        int forward_count = 0; 
        int backward_count = 0; 
        int comp_size = 0;

        bfs(graph, start, NULL, -1, forward, &forward_count, NULL, NULL);
        bfs(rev, rev->nodes[i], NULL, -1, backward, &backward_count, NULL, NULL);
        
        if (forward_count > 1 && backward_count > 1) {
            for (int fi = 0; fi < forward_count; fi++) {
                for (int bi = 0; bi < backward_count; bi++) {
                    if (strcmp(forward[fi]->name,backward[bi]->name) == 0) {
                        int idx = get_node_index(graph, forward[fi]);
                        if (!visited[idx]) {
                            visited[idx] = true;
                            component_nodes[comp_size++] = forward[fi];
                        }
                        break;
                    }
                }
            }
        }
        if (comp_size > 0) {
            Graph *subgraph = copy_subgraph(graph, component_nodes, comp_size);
            if (!subgraph) {
                for (int k = 0; k < component_count; k++) { 
                    free(components[k]);
                }
                free(components);
                free(forward); 
                free(backward); 
                free(component_nodes);
                free(visited);
                graph_free(rev);
                free(rev);
                return NULL;
            }
            components[component_count] = subgraph;
            component_count++;
        }
        free(forward);
        free(backward);
        free(component_nodes);
    }

    free(visited);
    graph_free(rev);

    *count_out = component_count;
    return components;
}

