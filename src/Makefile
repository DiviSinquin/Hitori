INCLUDEDIR=../include

CFLAGS= -std=c11 -Wall -Wextra -g
CPPFLAGS=-I$(INCLUDEDIR)
CC = gcc

all: hitori

hitori: hitori.o grid.o grid_io.o heuristics.o generate.o
	$(CC) $(CFLAGS) -o hitori hitori.o grid.o grid_io.o heuristics.o generate.o


hitori.o: hitori.c 
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^

grid.o: grid.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^

grid_io.o : grid_io.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^

heuristics.o : heuristics.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^

generate.o : generate.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $^



clean :
	@rm -f *.o hitori $(INCLUDEDIR)/*.gch ../hitori


help : 
	@echo "make ALL : build hitori project"
	@echo "make clean : remove intermediates files"
	@echo "make help : print help"
