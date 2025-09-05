EXEC = PJ3
CC = g++
CFLAGS = -c -Wall
#
$(EXEC) :main.o util.o heap.o graph.o stack.o
	$(CC) -o $(EXEC) main.o util.o heap.o graph.o stack.o
#
main.o	:main.cpp util.h
	$(CC) $(CFLAGS) main.cpp
#
util.o	:util.cpp util.h graph.h
	$(CC) $(CFLAGS) util.cpp
#
heap.o	:heap.cpp heap.h datastructs.h
	$(CC) $(CFLAGS) heap.cpp
#
stack.o	:stack.cpp stack.h datastructs.h
	$(CC) $(CFLAGS) stack.cpp
#
graph.o	:graph.cpp graph.h heap.h stack.h
	$(CC) $(CFLAGS) graph.cpp
# 

