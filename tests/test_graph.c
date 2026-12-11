#include "graph.h"
#include <assert.h>

int main(void) {
    Graph *graph = graph_create(3);
    assert(graph != NULL);
    assert(!graph_has_connection(graph, 0, 1));
    assert(graph_add_connection(graph, 0, 1) == 0);
    assert(graph_has_connection(graph, 0, 1));
    assert(graph_has_connection(graph, 1, 0));
    assert(graph_add_connection(graph, 1, 0) == 1);
    assert(graph_add_connection(graph, 1, 1) == -1);
    assert(graph_add_connection(graph, 0, 3) == -1);
    graph_destroy(graph);
    assert(graph_create(0) == NULL);
    return 0;
}
