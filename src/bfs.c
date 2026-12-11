#include "bfs.h"
#include <stdlib.h>

size_t bfs_traverse(const Graph *graph, size_t start, size_t *order, size_t capacity) {
    if (graph == NULL || order == NULL || start >= graph->computer_count || capacity == 0) {
        return 0;
    }

    size_t *queue = malloc(graph->computer_count * sizeof(*queue));
    unsigned char *visited = calloc(graph->computer_count, sizeof(*visited));
    if (queue == NULL || visited == NULL) {
        free(queue);
        free(visited);
        return 0;
    }

    size_t front = 0;
    size_t back = 0;
    size_t count = 0;

    queue[back++] = start;
    visited[start] = 1;

    while (front < back && count < capacity) {
        size_t current = queue[front++];
        order[count++] = current;

        for (size_t next = 0; next < graph->computer_count; ++next) {
            if (graph_has_connection(graph, current, next) && !visited[next]) {
                visited[next] = 1;
                queue[back++] = next;
            }
        }
    }

    free(queue);
    free(visited);
    return count;
}
