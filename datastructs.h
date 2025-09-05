#ifndef DATASTRUCTS_H
#define DATASTRUCTS_H

#include <stdlib.h>

/*
 *Jon Sterling
 *1223496365
 **/


typedef enum COLOR {white = 0, grey, black};

typedef struct TAG_VERTEX{
	int index;
	COLOR color;
	float key;
	int pi;
	int pos;
}VERTEX;
typedef VERTEX *pVERTEX;

typedef struct TAG_EDGE{
	int index;
	int u;
	int v;
	float w;
	TAG_EDGE *next;
}EDGE;
typedef EDGE *pEDGE;

#endif
