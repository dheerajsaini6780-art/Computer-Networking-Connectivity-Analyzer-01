#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H
#include "graph.h"
int write_traversal(const char *path, const Graph *graph, const size_t *order, size_t count);
int write_connectivity_report(const char *path, const Graph *graph);
int write_network_report(const char *path, const Graph *graph);
#endif
