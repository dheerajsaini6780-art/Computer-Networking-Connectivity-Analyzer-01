#include "bfs.h"
#include <stdlib.h>

size_t bfs_traverse(const Graph *g, size_t start, size_t *order, size_t capacity) {
    if (!g || !order || start >= g->vertex_count || capacity == 0) return 0;
    size_t *queue = malloc(g->vertex_count * sizeof(*queue));
    unsigned char *seen = calloc(g->vertex_count, 1);
    if (!queue || !seen) { free(queue); free(seen); return 0; }
    size_t head = 0, tail = 0, count = 0; queue[tail++] = start; seen[start] = 1;
    while (head < tail && count < capacity) {
        size_t v = queue[head++]; order[count++] = v;
        for (size_t w = 0; w < g->vertex_count; ++w)
            if (graph_has_edge(g, v, w) && !seen[w]) { seen[w] = 1; queue[tail++] = w; }
    }
    free(queue); free(seen); return count;
}
