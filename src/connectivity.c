#include "connectivity.h"
#include <stdlib.h>

size_t graph_component_count(const Graph *g) {
    if (!g) return 0;
    unsigned char *seen = calloc(g->vertex_count, 1); size_t *queue = malloc(g->vertex_count * sizeof(*queue));
    if (g->vertex_count && (!seen || !queue)) { free(seen); free(queue); return 0; }
    size_t components = 0;
    for (size_t s = 0; s < g->vertex_count; ++s) if (!seen[s]) {
        ++components; size_t head = 0, tail = 0; queue[tail++] = s; seen[s] = 1;
        while (head < tail) { size_t v = queue[head++]; for (size_t w = 0; w < g->vertex_count; ++w)
            if (graph_has_edge(g, v, w) && !seen[w]) { seen[w] = 1; queue[tail++] = w; } }
    }
    free(seen); free(queue); return components;
}

int graph_is_connected(const Graph *g) { return g && g->vertex_count > 0 && graph_component_count(g) == 1; }
