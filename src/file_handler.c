#include "file_handler.h"
#include "connectivity.h"
#include "network_stats.h"
#include <stdio.h>

int write_traversal(const char *path, const Graph *g, const size_t *order, size_t count) {
    FILE *f = fopen(path, "w"); if (!f) return -1;
    for (size_t i = 0; i < count; ++i) fprintf(f, "%s%s", i ? " -> " : "", graph_get_name(g, order[i]));
    fputc('\n', f); return fclose(f) == 0 ? 0 : -1;
}
int write_connectivity_report(const char *path, const Graph *g) {
    FILE *f = fopen(path, "w"); if (!f) return -1;
    fprintf(f, "Connected: %s\nComponents: %zu\n", graph_is_connected(g) ? "yes" : "no", graph_component_count(g));
    return fclose(f) == 0 ? 0 : -1;
}
int write_network_report(const char *path, const Graph *g) {
    FILE *f = fopen(path, "w"); if (!f) return -1;
    fprintf(f, "Nodes: %zu\nEdges: %zu\nAverage degree: %.2f\nMaximum degree: %zu\nIsolated nodes: %zu\n",
        g ? g->vertex_count : 0, network_edge_count(g), network_average_degree(g), network_max_degree(g), network_isolated_count(g));
    return fclose(f) == 0 ? 0 : -1;
}
