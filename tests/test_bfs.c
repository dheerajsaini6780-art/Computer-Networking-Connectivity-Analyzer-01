#include "bfs.h"
#include <assert.h>

int main(void) {
    Graph *graph = graph_create(4);
    assert(graph != NULL);
    assert(graph_add_connection(graph, 0, 1) == 0);
    assert(graph_add_connection(graph, 0, 2) == 0);
    assert(graph_add_connection(graph, 1, 3) == 0);

    size_t order[4];
    assert(bfs_traverse(graph, 0, order, 4) == 4);
    assert(order[0] == 0 && order[1] == 1 && order[2] == 2 && order[3] == 3);
    assert(bfs_traverse(graph, 0, order, 2) == 2);
    assert(bfs_traverse(graph, 4, order, 4) == 0);

    graph_destroy(graph);
    return 0;
}
