#include "graph.h"
#include <iostream>
/*
 *Jon Sterling
 *1223496365
 **/

int pathstate = 0; //1 on shortest path computed
int s_curr = 0, t_curr = 0;

int printLen(VERTEX* end, int s, int t){
	if(s_curr == s && (t_curr == t || t_curr == 0)){
		fprintf(stdout, "The length of the shortest path from %d to %d is: %8.2f\n", s, t, end->key);
	}
	else if(pathstate == 0){
		fprintf(stdout,"There is no path from %d to %d.", s, t);
	}
	else{
		fprintf(stderr, "Invalid command.\n");
	}
	return 1;
}

int printPath(STACK* st, int s, int t){
	if(s_curr != s && t_curr != t){
		fprintf(stderr, "Invalid command.\n");
	}
	else if(pathstate == 0){
		fprintf(stdout,"There is no path from <%d> to <%d>.\n", s, t);
	}
	else{
		VERTEX* tmp;
		fprintf(stdout, "The shortest path from %d to %d is:\n", s, t);
		while(st->size > 1){
			tmp = pop(st);
			fprintf(stdout, "[%d:%8.2f]-->", tmp->index, tmp->key);
		}
		tmp = pop(st);
		fprintf(stdout, "[%d:%8.2f].\n", tmp->index, tmp->key);
	}
	//free(st);
	return 1;	
}

int Dijkstra(VERTEX *V[], EDGE *Adj[], int n, VERTEX *s, VERTEX *t){
	//printf("\nDIJKSTRA!\n");
	STACK* stack = init_stack(n);
	pathstate = 0;
	s_curr = s->index;
	(t) ? t_curr = t->index : t_curr = 0;
	HEAP* Q = BuildHeap(NULL, 0, n);
	minInsertion(Q,s);	
	ELEMENT *u;

	while(Q->size > 0){
		u = ExtractMin(Q);
		u->color = black;
		//t found
		if(t && u->index == t->index){
			pathstate = 1;
			free(Q);
			return 1;
		}
		
		EDGE *tempE = Adj[(u->index)-1];
		//printf("[u:%d]w=%f\n",u->index, u->key);
		while(tempE){ //for all edges adjacent to u

			if(V[(tempE->v)-1]->color == white){
				V[(tempE->v)-1]->key = u->key + tempE->w;
				V[(tempE->v)-1]->pi = u->index;
				V[(tempE->v)-1]->color = grey;
				V[(tempE->v)-1]->pos = minInsertion(Q,V[(tempE->v)-1]);
				
			}
			else if(V[(tempE->v)-1]->key > u->key + tempE->w){
				V[(tempE->v)-1]->key = u->key + tempE->w;
				V[(tempE->v)-1]->pi = u->index;
				DecreaseKey(Q, V[(tempE->v)-1]->pos, V[(tempE->v)-1]->key);
				
			}
			//printf("----------\n");
			tempE = tempE->next;	
		}		
		//printf("all edges for vertex %d done.\n\n", u->index);

	}
	pathstate = 1;
	//printf("%d\n",pathstate);
	free(Q);
	return 1;
}



