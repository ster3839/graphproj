#ifndef GRAPH_H
#define GRAPH_H

#include "heap.h"
#include "stack.h"

/*
 *Jon Sterling
 *1223496365
 **/

int printLen(VERTEX* end, int s, int t);
int printPath(STACK* st, int s, int t);
int Dijkstra(VERTEX *V[], EDGE *Adj[], int n, VERTEX *s, VERTEX *t);

#endif
