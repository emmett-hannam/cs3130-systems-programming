CC=clang
CFLAGS=-std=c11 -Wall -pedantic -fsanitize=address
LDFLAGS=-Wall -pedantic -fsanitize=address -lm

.PHONY: all clean

all: gettimings

clean:
	rm --force gettimings.o timings.txt

gettimings: gettimings.o
	$(CC) $(LDFLAGS) -o gettimings gettimings.o

gettimings.o: gettimings.c gettimings.h
	$(CC) $(CFLAGS) -o gettimings.o -c gettimings.c
