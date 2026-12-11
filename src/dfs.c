#include "dfs.h"
#include <stdlib.h>

static void visit_computer(const Graph *graph, size_t current,
                           unsigned char *visited, size_t *order,
                           size_t capacity, size_t *count) {
    if (*count >= capacity) {
        return;
    }

    visited[current] = 1;
    order[(*count)++] = current;

    for (size_t next = 0; next < graph->computer_count && *count < capacity; ++next) {
        if (graph_has_connection(graph, current, next) && !visited[next]) {
            visit_computer(graph, next, visited, order, capacity, count);
        }
    }
}

size_t dfs_traverse(const Graph *graph, size_t start, size_t *order, size_t capacity) {
    if (graph == NULL || order == NULL || start >= graph->computer_count || capacity == 0) {
        return 0;
    }

    unsigned char *visited = calloc(graph->computer_count, sizeof(*visited));
    if (visited == NULL) {
        return 0;
    }

    size_t count = 0;
    visit_computer(graph, start, visited, order, capacity, &count);
    free(visited);
    return count;
}
