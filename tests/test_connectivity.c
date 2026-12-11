#include "connectivity.h"
#include <assert.h>
int main(void) { Graph *g = graph_create(3); graph_add_edge(g,0,1,0); assert(!graph_is_connected(g)); assert(graph_component_count(g)==2); graph_destroy(g); return 0; }
