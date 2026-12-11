#include "connectivity.h"
#include <stdlib.h>

int graph_has_path(const Graph *graph, size_t source, size_t destination) {
    if (graph == NULL || source >= graph->computer_count || destination >= graph->computer_count) {
        return -1;
    }
    if (source == destination) {
        return 1;
    }

    size_t *queue = malloc(graph->computer_count * sizeof(*queue));
    unsigned char *visited = calloc(graph->computer_count, sizeof(*visited));
    if (queue == NULL || visited == NULL) {
        free(queue);
        free(visited);
        return -1;
    }

    size_t front = 0;
    size_t back = 0;
    queue[back++] = source;
    visited[source] = 1;
    int found = 0;

    while (front < back && !found) {
        size_t current = queue[front++];
        for (size_t next = 0; next < graph->computer_count; ++next) {
            if (graph_has_connection(graph, current, next) && !visited[next]) {
                if (next == destination) {
                    found = 1;
                    break;
                }
                visited[next] = 1;
                queue[back++] = next;
            }
        }
    }

    free(queue);
    free(visited);
    return found;
}

size_t graph_component_count(const Graph *graph) {
    if (graph == NULL) {
        return 0;
    }

    size_t *queue = malloc(graph->computer_count * sizeof(*queue));
    unsigned char *visited = calloc(graph->computer_count, sizeof(*visited));
    if (queue == NULL || visited == NULL) {
        free(queue);
        free(visited);
        return 0;
    }

    size_t component_count = 0;
    for (size_t start = 0; start < graph->computer_count; ++start) {
        if (visited[start]) {
            continue;
        }

        ++component_count;
        size_t front = 0;
        size_t back = 0;
        queue[back++] = start;
        visited[start] = 1;

        while (front < back) {
            size_t current = queue[front++];
            for (size_t next = 0; next < graph->computer_count; ++next) {
                if (graph_has_connection(graph, current, next) && !visited[next]) {
                    visited[next] = 1;
                    queue[back++] = next;
                }
            }
        }
    }

    free(queue);
    free(visited);
    return component_count;
}

int graph_is_connected(const Graph *graph) {
    return graph != NULL && graph_component_count(graph) == 1;
}
