#ifndef UI_GRAPH_H
#define UI_GRAPH_H

#include "graph.h"

Err ui_graph_remove_edge(Graph *g);
Err ui_graph_remove_vertex(Graph *g);
Err ui_graph_add_vert(Graph *g);
Err ui_graph_add_edge(Graph *g);
Err ui_graph_modify_edge(Graph *g);
Err ui_graph_modify_vertex(Graph *g);
void export_graph_to_png(Graph *g);
Err ui_find_friends(Graph *g);
Err ui_find_shortest_path(Graph *g);
Err ui_graph_find_scc(Graph *g);

#endif
