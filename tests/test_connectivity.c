#include "connectivity.h"
#include <assert.h>

int main(void) {
    Graph *graph = graph_create(6);
    assert(graph != NULL);
    assert(graph_add_connection(graph, 0, 1) == 0);
    assert(graph_add_connection(graph, 1, 2) == 0);
    assert(graph_add_connection(graph, 3, 4) == 0);

    assert(graph_has_path(graph, 0, 2) == 1);
    assert(graph_has_path(graph, 2, 0) == 1);
    assert(graph_has_path(graph, 0, 4) == 0);
    assert(graph_has_path(graph, 5, 5) == 1);
    assert(graph_has_path(graph, 6, 1) == -1);
    assert(graph_component_count(graph) == 3);
    assert(!graph_is_connected(graph));

    graph_destroy(graph);

    graph = graph_create(4);
    assert(graph != NULL);
    for (size_t first = 0; first < 4; ++first) {
        for (size_t second = first + 1; second < 4; ++second) {
            assert(graph_add_connection(graph, first, second) == 0);
        }
    }
    assert(graph_is_connected(graph));
    assert(graph_component_count(graph) == 1);
    for (size_t first = 0; first < 4; ++first) {
        for (size_t second = 0; second < 4; ++second) {
            assert(graph_has_path(graph, first, second) == 1);
        }
    }
    graph_destroy(graph);

    graph = graph_create(1);
    assert(graph != NULL);
    assert(graph_is_connected(graph));
    assert(graph_component_count(graph) == 1);
    graph_destroy(graph);
    return 0;
}
