#ifndef NETWORK_STATS_H
#define NETWORK_STATS_H
#include "graph.h"
size_t network_edge_count(const Graph *graph);
double network_average_degree(const Graph *graph);
size_t network_isolated_count(const Graph *graph);
size_t network_max_degree(const Graph *graph);
#endif
