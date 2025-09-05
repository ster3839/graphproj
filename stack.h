#ifndef STACK_H
#define STACK_H

#include "datastructs.h"

/*
 *Jon Sterling
 *1223496365
 **/

typedef struct TAG_STACK{
	int size;
	pVERTEX *E;
}STACK;

//typedef STACK* pStack;

STACK* init_stack(int cap);
int push(STACK* pSTACK, pVERTEX vert);
pVERTEX pop(STACK* pSTACK);

#endif

