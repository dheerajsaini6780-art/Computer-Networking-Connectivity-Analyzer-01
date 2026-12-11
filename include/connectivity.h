#ifndef CONNECTIVITY_H
#define CONNECTIVITY_H
#include "graph.h"
int graph_is_connected(const Graph *graph);
size_t graph_component_count(const Graph *graph);
#endif
