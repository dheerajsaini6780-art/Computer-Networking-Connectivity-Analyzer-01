#ifndef CONNECTIVITY_H
#define CONNECTIVITY_H

#include "graph.h"

/* Returns 1 if a path exists, 0 if not, and -1 if the request cannot be checked. */
int graph_has_path(const Graph *graph, size_t source, size_t destination);
int graph_is_connected(const Graph *graph);
size_t graph_component_count(const Graph *graph);

#endif
