#include "util.h"

/*
 *Jon Sterling
 *1223496365
 **/

FILE *fp;
pVERTEX *ipath;
pEDGE *Adj;
STACK* pth;
int len;

int init_util(char *gtype, char *fname){//add char *gtype
	int n, m, u, v, in;
	float w;
	char buff;
	char ud[] = "Undirected";
	fp = fopen(fname, "r");
	if(!fp){
		exit(1);
	}
	fscanf(fp, "%d", &n);
	fscanf(fp, "%c", &buff);
	fscanf(fp, "%d", &m);
	fscanf(fp, "%c", &buff);//first line read

	//init V
	ipath = (pVERTEX *)calloc(n+1, sizeof(pVERTEX));
	for(int i = 0; i < n; i++){
		ipath[i] = (VERTEX *)calloc(1, sizeof(VERTEX));
		ipath[i]->color = white;
		ipath[i]->index = i+1;
		ipath[i]->key = FLT_MAX;
//		printf("vertex %d initialized\n", V[i]->index);
	}	
	//init Adj reference
	EDGE *tempE = NULL;
	Adj = (pEDGE *)calloc(m+1, sizeof(pEDGE));
	//read from file and build Adj list
	for(int i = 0; i < m; i++){
		fscanf(fp, "%d", &in);
		fscanf(fp, "%c", &buff);
		fscanf(fp, "%d", &u);
		fscanf(fp, "%c", &buff);
		fscanf(fp, "%d", &v);
		fscanf(fp, "%c", &buff);
		fscanf(fp, "%f", &w);
		fscanf(fp, "%c", &buff);
//		printf("(read in) %d\n",u);
		if(Adj[u-1]){
			tempE = Adj[u-1];
			Adj[u-1] = (EDGE *)calloc(1,sizeof(EDGE));
			Adj[u-1]->next = tempE;
		}
		else{
//			printf("NULL!\n");
			Adj[u-1] = (EDGE *)calloc(1,sizeof(EDGE));
//			printf("pointer moved!\n");
		}
		Adj[u-1]->index = in;
		Adj[u-1]->u = u;
		Adj[u-1]->v = v;
		Adj[u-1]->w = w;
//		printf("[%d] Edge %d->%d w:%f\n",Adj[u-1]->index, Adj[u-1]->u, Adj[u-1]->v, Adj[u-1]->w
		//if Undirected...
		if(strcmp(gtype, ud) == 0){
			if(Adj[v-1]){
				tempE = Adj[v-1];
				Adj[v-1] = (EDGE *)calloc(1,sizeof(EDGE));
				Adj[v-1]->next = tempE;
				
			}
			else{
				Adj[v-1] = (EDGE *)calloc(1,sizeof(EDGE));
			}
			Adj[v-1]->index = (-1)*in;
			Adj[v-1]->u = v;
			Adj[v-1]->v = u;
			Adj[v-1]->w = w;
//			printf("[%d] Edge %d->%d w:%f\n",Adj[v-1]->index, Adj[v-1]->u, Adj[v-1]->v, Adj[v-1]->w);
			
		}
	}
	fclose(fp);
	len = n;
	loop();
	return 1;
}

pVERTEX* makePath(pVERTEX *S){
	pVERTEX *T = (pVERTEX *)calloc(len+1, sizeof(pVERTEX));
	for(int i = 0; i < len; i++){
		T[i] = (VERTEX *)calloc(1, sizeof(VERTEX));
		T[i]->color = white;
		T[i]->index = S[i]->index;
		T[i]->key = S[i]->key;
//		printf("vertex %d initialized\n", V[i]->index);
	}
	return T;	
	
}

int loop(){
	pth = init_stack(len);
	std::string cmd;
	int s,t;
	EDGE *tempE;
	pVERTEX *V;
	while(1){
		std::cin >> cmd;
		//fprintf(stdin,"%s", str);
		if(cmd == "?"){
			fprintf(stdout,"SinglePair\n");
			fprintf(stdout,"SingleSource\n");
			fprintf(stdout,"PrintLength\n");
			fprintf(stdout,"PrintPath\n");
			fprintf(stdout,"PrintADJ\n");
			fprintf(stdout,"Vert\n");
			fprintf(stdout,"Stop\n");
			
			
		}
		else if(cmd == "Stop"){
			break;
		}
		else if((int)cmd.find("SinglePair") == 0){
			if(V){
				free(V);
			}
			V = makePath(ipath);
			std::cin >> s >> t;
			V[s-1]->key = 0.0;
			V[s-1]->color = grey;
			//dijkstra
			Dijkstra(V, Adj, len, V[s-1], V[t-1]);
			//garbagecollector++;	
			
		}
		else if((int)cmd.find("SingleSource") == 0){
			if(V){
				free(V);
			}
			V = makePath(ipath);
			std::cin >> s;
			V[s-1]->key = 0.0;
			V[s-1]->color = grey;
			Dijkstra(V, Adj, len, V[s-1], NULL);
			//garbagecollector++;
			
		}
		else if((int)cmd.find("PrintLength") == 0){
			std::cin >> s >> t;
			//printlen
			if(V[t-1]->key == FLT_MAX){
				fprintf(stdout, "There is no path from %d to %d.\n", s, t);
			}
			else{
				printLen(V[t-1], s, t);
			}
		}
		else if((int)cmd.find("PrintPath") == 0){
			std::cin >> s >> t;
			//printpath
			pVERTEX tmp = V[t-1];
			if(tmp->key == FLT_MAX){
				fprintf(stdout, "There is no path from %d to %d.\n", s, t);
			}
			else{
				while(tmp->pi){
					//printf("%d\n", tmp->index);
					push(pth, tmp);
					tmp = V[(tmp->pi)-1];
				}
				push(pth,tmp);
				printPath(pth, s, t);
				free(pth);
				pth = init_stack(len);
			}
		}
		else if(cmd == "PrintADJ"){
			//print adj
			for(int i = 0; i < len; i++){
				tempE = Adj[i];
				if(tempE){
					fprintf(stdout, "ADJ[%d]:", i+1);
				}
				while(tempE->next){
					fprintf(stdout, "-->[%d %d: %4.2f]", tempE->u, tempE->v, tempE->w);
					tempE = tempE->next;
				}
				fprintf(stdout, "-->[%d %d: %4.2f]\n",tempE->u,tempE->v, tempE->w);
			}			
		}
		else if((int)cmd.find("vert") == 0){
			//print all verticies
			int v;
			std::cin >> v;
			printf("v[%d]: w = %f\n", V[v-1]->index, V[v-1]->key);
		
			
		}

		else{
			fprintf(stderr, "Invalid command.\n");
		}
		

	}
	free(V);
	free(ipath);
	return 1;
}

