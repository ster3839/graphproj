#ifndef HEAP_H
#define HEAP_H
#include <stdio.h>
#include <cfloat>
#include "datastructs.h"
/*
 *Jon Sterling
 *1223496365
 **/

typedef VERTEX ELEMENT;
typedef ELEMENT *pELEMENT;
typedef struct TAG_HEAP{
	int capacity;
	int size;
	pELEMENT *H;
}HEAP;
//typedef HEAP *heap;

void Heapify(HEAP* h, int i);
HEAP* BuildHeap(VERTEX *V[], int n, int cap);
ELEMENT* ExtractMin(HEAP* h);
void printHeap(HEAP* h);
int minInsertion(HEAP* h, ELEMENT* e);
int DecreaseKey(HEAP* h, int pos, float newKey);

#endif
