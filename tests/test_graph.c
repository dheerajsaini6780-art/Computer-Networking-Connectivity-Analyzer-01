#include "graph.h"
#include <assert.h>
int main(void) { Graph *g = graph_create(2); assert(g); assert(graph_add_edge(g, 0, 1, 0) == 0); assert(graph_has_edge(g, 1, 0)); graph_destroy(g); return 0; }
