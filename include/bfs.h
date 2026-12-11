#ifndef BFS_H
#define BFS_H
#include "graph.h"
size_t bfs_traverse(const Graph *graph, size_t start, size_t *order, size_t capacity);
#endif
