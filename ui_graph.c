#include <stdio.h>
#include <stdlib.h>
#include "graph.h"
#include "error_codes.h"
#include "input.h"
#include <readline/readline.h>
#include <graphviz/gvc.h>

Err ui_graph_remove_edge(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    char *from_name = readline("Input from_name vert: ");
    if (!from_name) {
        printf("Err eof\n");
        return ERR_EOF;
    }

    char *to_name = readline("Input to_name of vert: ");
    if (!to_name) {
        printf("Err eof\n");
        free(from_name);
        return ERR_EOF;
    }

    Err err = graph_remove_edge(g, from_name, to_name);
    free(to_name);
    free(from_name);

    if (err) {
        printf("Err graph_remove_edge\n");
        return err;
    } 
    printf("Edge is deleted!\n");
    return ERR_OK;
}

Err ui_graph_remove_vertex(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    char *name = readline("Input name of vert to del: ");
    if (!name) {
        printf("Err eof\n");
        return ERR_EOF;
    }

    Err err = graph_remove_vertex(g, name);
    free(name);

    if (err) {
        printf("Err graph_remove_vertex\n");
        return err;
    }
    printf("Vert is deleted!\n");
    return ERR_OK;
}

Err ui_graph_add_vert(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    char *name = readline("Input name of vert to insert: ");
    if (!name) {
        printf("Err eof\n");
        return ERR_EOF;
    }
    
    Err err = graph_add_vert(g, name);
    free(name);

    if (err) {
        printf("Err graph_add_vert\n");
        return err;
    }
    printf("Vert is inserted!\n");
    return ERR_OK;
}

Err ui_graph_add_edge(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    char *from_name = readline("Input name of from_name of vert: ");
    if (!from_name) {
        printf("Err eof\n");
        return ERR_EOF;
    }
    char *to_name = readline("Input to_name of vert: ");
    if (!to_name) {
        printf("Err eof\n");
        free(from_name);
        return ERR_EOF;
    }

    int rating = 0;
    printf("Input rating in [-10; 10]: ");
    Err err = input_rating(&rating);
    if (err) {
        free(to_name);
        free(from_name);
        return err;
    }

    err = graph_add_edge(g, from_name, to_name, rating);
    free(to_name);
    free(from_name);

    if (err) {
        printf("Err graph_add_edge\n");
        return err;
    }
    printf("Edge is inserted!\n");
    return ERR_OK;
}

Err ui_graph_modify_vertex(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    char *old_name = readline("Input old name of vert: ");
    if (!old_name) {
        printf("Err eof\n");
        return ERR_EOF;
    }
    char *new_name = readline("Input new_name of vert: ");
    if (!new_name) {
        printf("Err eof\n");
        free(old_name);
        return ERR_EOF;
    }
    
    Err err = graph_modify_vertex(g, old_name, new_name);
    free(old_name);
    free(new_name);

    if (err) {
        printf("Err graph_modify_vertex\n");
        return err;
    }
    printf("Vertex is modify!\n");
    return ERR_OK;
}

Err ui_graph_modify_edge(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    char *from_name = readline("Input name of from_name of vert: ");
    if (!from_name) {
        printf("Err eof\n");
        return ERR_EOF;
    }
    char *to_name = readline("Input to_name of vert: ");
    if (!to_name) {
        printf("Err eof\n");
        free(from_name);
        return ERR_EOF;
    }

    int new_rating = 0;
    printf("Input rating in [-10; 10]: ");
    Err err = input_rating(&new_rating);
    if (err) {
        free(to_name);
        free(from_name);
        return err;
    }
    
    err = graph_modify_edge(g, from_name, to_name, new_rating);
    free(from_name);
    free(to_name);

    if (err) {
        printf("Err graph_modify_edge\n");
        return err;
    }
    printf("Edge is modified!\n");
    return ERR_OK;
}

void export_graph_to_png(Graph *g) {
    if (!g) {
        printf("Ошибка: неверные параметры\n");
        return;
    }

    Agraph_t *dot_graph = agopen("SocialGraph", Agdirected, NULL);

    agsafeset(dot_graph, "rankdir", "LR", "");
    agsafeset(dot_graph, "dpi", "300", "");

    Agnode_t **gv_nodes = malloc(g->node_count * sizeof(Agnode_t*));

    for (int i = 0; i < g->node_count; i++) {
        gv_nodes[i] = agnode(dot_graph, g->nodes[i]->name, 1);

        agsafeset(gv_nodes[i], "shape", "circle", "");
        agsafeset(gv_nodes[i], "style", "filled", "");
        agsafeset(gv_nodes[i], "fillcolor", "lightblue", "");
        agsafeset(gv_nodes[i], "fontname", "Arial", "");
    }

    for (int i = 0; i < g->node_count; i++) {
        Node *current_node = g->nodes[i];

        for (int j = 0; j < current_node->edge_count; j++) {
            Edge *edge = current_node->edges[j];

            Agnode_t *from = gv_nodes[i];
            Agnode_t *to = NULL;

            for (int k = 0; k < g->node_count; k++) {
                if (g->nodes[k] == edge->to) {
                    to = gv_nodes[k];
                    break;
                }
            }

            if (!to) continue;

            Agedge_t *dot_edge = agedge(dot_graph, from, to, NULL, 1);

            if (edge->rating > 0) {
                agsafeset(dot_edge, "color", "green", "");
            } else if (edge->rating < 0) {
                agsafeset(dot_edge, "color", "red", "");
            } else {
                agsafeset(dot_edge, "color", "gray", "");
            }

            char rating_label[16];
            snprintf(rating_label, sizeof(rating_label), "%d", edge->rating);
            agsafeset(dot_edge, "label", rating_label, "");
        }
    }

    GVC_t *gvc = gvContext();
    gvLayout(gvc, dot_graph, "dot");

    gvRenderFilename(gvc, dot_graph, "png", "graph.png");
    printf("Граф сохранен в файл\n");

    gvFreeLayout(gvc, dot_graph);
    agclose(dot_graph);
    gvFreeContext(gvc);
    free(gv_nodes);
}

Err ui_find_friends(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    char *start_name = readline("Input name of start vert: ");
    if (!start_name) {
        printf("Err eof\n");
        return ERR_EOF;
    }
    
    int max_depth = 0;
    printf("Input max_depth: ");
    Err err = input_int(&max_depth);
    if (err) {
        free(start_name);
        return err;
    }
    
    err = find_friends(g, start_name, max_depth);
    free(start_name);

    if (err) {
        printf("Err find_friends\n");
        return err;
    }
    printf("We find_friends!\n");
    return ERR_OK;
}

Err ui_find_shortest_path(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    char *start_name = readline("Input name of start vert: ");
    if (!start_name) {
        printf("Err eof\n");
        return ERR_EOF;
    }
    char *end_name = readline("Input name of end vert: ");
    if (!end_name) {
        printf("Err eof\n");
        free(start_name);
        return ERR_EOF;
    }
    
    Err err = find_shortest_path(g, start_name, end_name);
    free(start_name);
    free(end_name);

    if (err) {
        printf("Err find_shortest_path!\n");
        return err;
    }
    return ERR_OK;
}

Err ui_graph_find_scc(Graph *g) {
    if (!g) {
        printf("Empty graph\n");
        return ERR_EMPTY_GRAPH;
    }
    
    int count_out = 0;
    Graph **graph_scc = graph_find_scc(g, &count_out);
    if (!graph_scc) {
        printf("Err find_scc\n");
        return ERR_FIND_SCC;
    }

    for (int i = 0; i < count_out; i++) {
        printf("Component: %d\n", i+1);
        print_graph(graph_scc[i]);
        graph_free(graph_scc[i]);
    }
    free(graph_scc);
    return ERR_OK;
}
