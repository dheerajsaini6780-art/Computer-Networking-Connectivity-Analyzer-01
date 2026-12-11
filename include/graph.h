#ifndef GRAPH_H
#define GRAPH_H

#include <stddef.h>

typedef struct {
    size_t computer_count;
    unsigned char *adjacency_matrix;
} Graph;

Graph *graph_create(size_t computer_count);
void graph_destroy(Graph *graph);
/* Returns 0 when added, 1 when already connected, and -1 for invalid IDs. */
int graph_add_connection(Graph *graph, size_t first, size_t second);
int graph_has_connection(const Graph *graph, size_t first, size_t second);

#endif
