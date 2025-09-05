
#include "heap.h"
/*
 *Jon Sterling
 *1223496365
 * */


void Heapify(HEAP* h, int i){
	int L = (2*i)+1;
	int R = (2*i)+2;
	int smallest = i;
	if(L < h->size){
		if(h->H[L]->key < h->H[i]->key){
			smallest = L;
		}
	}
	//does R exist?
	if(R < h->size){
		if(h->H[R]->key < h->H[smallest]->key){
			smallest = R;
		}
	}
	if(i != smallest){
		ELEMENT* Stemp = h->H[i];
		h->H[i] = h->H[smallest];
		h->H[smallest] = Stemp;
		Heapify(h, smallest);
	}
	return;
}

HEAP* BuildHeap(VERTEX *V[], int n, int cap){
	HEAP* heap = (HEAP*)calloc(1, sizeof(HEAP));
	if(!heap){
		return (HEAP *){NULL};
	}
	heap->capacity = cap;//both n and cap should use 0 indexing
	heap->size = n;
	heap->H = (ELEMENT**)calloc(cap, sizeof(ELEMENT));
	if(!heap->H){	
		fprintf(stderr, "Error: Cannot allocate memory for min heap array\n");
		return (HEAP *){NULL};
	}
	if(!V){
		return heap;
	}
	for(int i = 0; i < n; i++){
		heap->H[i] = (ELEMENT*)calloc(1,sizeof(ELEMENT));
		heap->H[i] = V[i];
	}
	for(int i = (n/2); i >= 0 ; i--){
		Heapify(heap, i);
	}
	return heap;
}

ELEMENT* ExtractMin(HEAP* h){
	/*
	if(h->size < 1){
		fprintf(stderr, "Error: null/empty heap\n");
		return (ELEMENT*){NULL};
	}*/
	ELEMENT *min = h->H[0];
	h->size--;
	if(h->size <1){
		return min;
	}
	h->H[0] = h->H[h->size];
	//free(h->H[h->size]);
	Heapify(h,0);
	return min;
}
int DecreaseKey(HEAP* h, int pos, float newKey){
	if(pos < h->size && h->H[pos]->key > newKey){
		h->H[pos]->key = newKey;
		while(pos > 0 && h->H[(pos+1)/2] > h->H[pos]){
			ELEMENT *tmp = h->H[pos];
			h->H[pos] = h->H[(pos+1)/2];
			h->H[(pos+1)/2] = tmp;
			pos = (pos+1)/2;
		}
		/*
		for(int i = h->size/2; i >= 0; i--){
			Heapify(h,i);
		}
		*/
		return 1;
	}
	return 0;
}

int  minInsertion(HEAP* h, ELEMENT* e){
	h->H[h->size] = (ELEMENT*)calloc(1,sizeof(ELEMENT));
	h->H[h->size] = e;
	h->size++;
	for(int i = h->size/2; i >= 0; i--){ 
		Heapify(h, i);
	}
	return h->size-1;
	
}

void printHeap(HEAP* h){
	printf("MinHeap:\nv[%d]:w=%f",h->H[0]->index, h->H[0]->key);
	for(int j = 1; j < h->size; j++){
		printf("\nv[%d]:w=%f",h->H[j]->index, h->H[j]->key);
	}
	printf("\n");
}
