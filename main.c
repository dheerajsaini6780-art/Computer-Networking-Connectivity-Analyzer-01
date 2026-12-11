#include "bfs.h"
#include "connectivity.h"
#include "dfs.h"
#include "file_handler.h"
#include "network_stats.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    const char *input = argc > 1 ? argv[1] : "data/network.txt";
    FILE *f = fopen(input, "r"); size_t vertices, edges;
    if (!f || fscanf(f, "%zu %zu", &vertices, &edges) != 2) {
        fprintf(stderr, "Cannot read network header from %s\n", input); if (f) fclose(f); return 1;
    }
    fclose(f); Graph *g = graph_create(vertices);
    if (!g || graph_load_file(g, input) != 0) { fprintf(stderr, "Invalid network file: %s\n", input); graph_destroy(g); return 1; }
    size_t *order = malloc(vertices * sizeof(*order));
    if (vertices && !order) { graph_destroy(g); return 1; }
    size_t count = vertices ? bfs_traverse(g, 0, order, vertices) : 0;
    write_traversal("output/bfs_output.txt", g, order, count);
    count = vertices ? dfs_traverse(g, 0, order, vertices) : 0;
    write_traversal("output/dfs_output.txt", g, order, count);
    write_connectivity_report("output/connectivity_report.txt", g);
    write_network_report("output/network_report.txt", g);
    printf("Analyzed %zu nodes and %zu links. Connected: %s\n", vertices, network_edge_count(g), graph_is_connected(g) ? "yes" : "no");
    free(order); graph_destroy(g); return 0;
}
