#include <stdio.h>
#include "stack.h"

/*
 *Jon Sterling
 *1223496365
 **/

STACK* init_stack(int cap){
	STACK* pStack = (STACK *)calloc(cap + 1,sizeof(STACK));
	pStack->E = (pVERTEX *)calloc(cap + 1,sizeof(pVERTEX));
	pStack->size = 0;
	return pStack;
}

int push(STACK* pStack, pVERTEX vert){
	pStack->E[pStack->size] = (VERTEX *)calloc(1,sizeof(VERTEX));
	pStack->E[pStack->size] = vert;
	pStack->size++;
	//printf("(pushed %d)\n", vert->index);
	return 1;
}

pVERTEX pop(STACK* pStack){
	pVERTEX vert = pStack->E[(pStack->size)-1];
	//printf("pop %d\n", vert->index);
	//free(pStack->E[pStack->size-1]);
	pStack->size--;
	return vert;
}


