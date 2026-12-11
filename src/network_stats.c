#include "network_stats.h"

size_t network_edge_count(const Graph *g) {
    if (!g) return 0;
    size_t n = 0;
    for (size_t i = 0; i < g->vertex_count; ++i) for (size_t j = i + 1; j < g->vertex_count; ++j)
        if (graph_has_edge(g, i, j) || graph_has_edge(g, j, i)) ++n;
    return n;
}
size_t network_max_degree(const Graph *g) {
    if (!g) return 0;
    size_t max = 0;
    for (size_t i = 0; i < g->vertex_count; ++i) { size_t d = 0;
        for (size_t j = 0; j < g->vertex_count; ++j) if (graph_has_edge(g, i, j) || graph_has_edge(g, j, i)) ++d;
        if (d > max) max = d;
    } return max;
}
double network_average_degree(const Graph *g) {
    return g && g->vertex_count ? (2.0 * (double)network_edge_count(g)) / (double)g->vertex_count : 0.0;
}
size_t network_isolated_count(const Graph *g) {
    if (!g) return 0;
    size_t count = 0;
    for (size_t i = 0; i < g->vertex_count; ++i) { int connected = 0;
        for (size_t j = 0; j < g->vertex_count; ++j) if (i != j && (graph_has_edge(g, i, j) || graph_has_edge(g, j, i))) { connected = 1; break; }
        if (!connected) ++count;
    } return count;
}
