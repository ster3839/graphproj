#ifndef UTIL_H
#define UTIL_H

#include <stdio.h>
#include <cfloat>
#include <cstring>
#include <string>
#include <iostream>
#include "datastructs.h"
#include "graph.h"
#include "stack.h"

/*
 *Jon Sterling
 *1223496365
 **/

int init_util(char *gtype, char *fname);
pVERTEX* makePath(pVERTEX *S);
int loop();



#endif
