#include "dfs.h"
#include <stdlib.h>

static void visit(const Graph *g, size_t v, unsigned char *seen, size_t *order, size_t cap, size_t *count) {
    if (*count >= cap) return;
    seen[v] = 1; order[(*count)++] = v;
    for (size_t w = 0; w < g->vertex_count && *count < cap; ++w)
        if (graph_has_edge(g, v, w) && !seen[w]) visit(g, w, seen, order, cap, count);
}

size_t dfs_traverse(const Graph *g, size_t start, size_t *order, size_t capacity) {
    if (!g || !order || start >= g->vertex_count || capacity == 0) return 0;
    unsigned char *seen = calloc(g->vertex_count, 1); if (!seen) return 0;
    size_t count = 0; visit(g, start, seen, order, capacity, &count); free(seen); return count;
}
