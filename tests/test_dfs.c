#include "dfs.h"
#include <assert.h>
int main(void) { Graph *g = graph_create(3); size_t order[3]; graph_add_edge(g,0,1,0); graph_add_edge(g,1,2,0); assert(dfs_traverse(g,0,order,3)==3); graph_destroy(g); return 0; }
