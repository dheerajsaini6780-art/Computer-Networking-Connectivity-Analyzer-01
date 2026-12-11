#ifndef GRAPH_H
#define GRAPH_H

#include <stddef.h>

typedef struct {
    size_t vertex_count;
    unsigned char *adjacency;
    char **names;
} Graph;

Graph *graph_create(size_t vertex_count);
void graph_destroy(Graph *graph);
int graph_add_edge(Graph *graph, size_t from, size_t to, int directed);
int graph_has_edge(const Graph *graph, size_t from, size_t to);
int graph_set_name(Graph *graph, size_t vertex, const char *name);
const char *graph_get_name(const Graph *graph, size_t vertex);
int graph_load_file(Graph *graph, const char *path);

#endif
