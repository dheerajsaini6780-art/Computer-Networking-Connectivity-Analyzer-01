#include "graph.h"
#include <stdlib.h>

Graph *graph_create(size_t computer_count) {
    if (computer_count == 0) {
        return NULL;
    }

    Graph *graph = malloc(sizeof(*graph));
    if (graph == NULL) {
        return NULL;
    }

    /* calloc checks the multiplication and clears every matrix cell to zero. */
    graph->adjacency_matrix = calloc(computer_count, computer_count);
    if (graph->adjacency_matrix == NULL) {
        free(graph);
        return NULL;
    }

    graph->computer_count = computer_count;
    return graph;
}

void graph_destroy(Graph *graph) {
    if (graph == NULL) {
        return;
    }

    free(graph->adjacency_matrix);
    free(graph);
}

int graph_has_connection(const Graph *graph, size_t first, size_t second) {
    if (graph == NULL || first >= graph->computer_count || second >= graph->computer_count) {
        return 0;
    }

    size_t cell = first * graph->computer_count + second;
    return graph->adjacency_matrix[cell] != 0;
}

int graph_add_connection(Graph *graph, size_t first, size_t second) {
    if (graph == NULL || first >= graph->computer_count || second >= graph->computer_count || first == second) {
        return -1;
    }

    if (graph_has_connection(graph, first, second)) {
        return 1;
    }

    size_t forward_cell = first * graph->computer_count + second;
    size_t reverse_cell = second * graph->computer_count + first;
    graph->adjacency_matrix[forward_cell] = 1;
    graph->adjacency_matrix[reverse_cell] = 1;
    return 0;
}
