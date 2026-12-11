#ifndef DFS_H
#define DFS_H
#include "graph.h"
size_t dfs_traverse(const Graph *graph, size_t start, size_t *order, size_t capacity);
#endif
