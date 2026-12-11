#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Graph *graph_create(size_t n) {
    Graph *g = calloc(1, sizeof(*g));
    if (!g) return NULL;
    g->vertex_count = n;
    g->adjacency = calloc(n * n, sizeof(*g->adjacency));
    g->names = calloc(n, sizeof(*g->names));
    if (n && (!g->adjacency || !g->names)) { graph_destroy(g); return NULL; }
    for (size_t i = 0; i < n; ++i) {
        char label[32]; snprintf(label, sizeof label, "Node%zu", i);
        if (graph_set_name(g, i, label) != 0) { graph_destroy(g); return NULL; }
    }
    return g;
}

void graph_destroy(Graph *g) {
    if (!g) return;
    if (g->names) for (size_t i = 0; i < g->vertex_count; ++i) free(g->names[i]);
    free(g->names); free(g->adjacency); free(g);
}

int graph_set_name(Graph *g, size_t v, const char *name) {
    if (!g || v >= g->vertex_count || !name) return -1;
    char *copy = malloc(strlen(name) + 1);
    if (!copy) return -1;
    strcpy(copy, name); free(g->names[v]); g->names[v] = copy; return 0;
}

const char *graph_get_name(const Graph *g, size_t v) {
    return g && v < g->vertex_count ? g->names[v] : NULL;
}

int graph_add_edge(Graph *g, size_t a, size_t b, int directed) {
    if (!g || a >= g->vertex_count || b >= g->vertex_count) return -1;
    g->adjacency[a * g->vertex_count + b] = 1;
    if (!directed) g->adjacency[b * g->vertex_count + a] = 1;
    return 0;
}

int graph_has_edge(const Graph *g, size_t a, size_t b) {
    return g && a < g->vertex_count && b < g->vertex_count &&
        g->adjacency[a * g->vertex_count + b] != 0;
}

/* File format: vertex_count edge_count, followed by edge pairs (zero-based). */
int graph_load_file(Graph *g, const char *path) {
    if (!g || !path) return -1;
    FILE *f = fopen(path, "r"); if (!f) return -1;
    size_t vertices, edges;
    if (fscanf(f, "%zu %zu", &vertices, &edges) != 2 || vertices != g->vertex_count) { fclose(f); return -1; }
    for (size_t i = 0; i < edges; ++i) {
        size_t a, b;
        if (fscanf(f, "%zu %zu", &a, &b) != 2 || graph_add_edge(g, a, b, 0) != 0) { fclose(f); return -1; }
    }
    fclose(f); return 0;
}
