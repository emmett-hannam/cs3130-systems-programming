CC=clang
CFLAGS=-std=c11 -Wall -pedantic -fsanitize=address
LDFLAGS=-Wall -pedantic -fsanitize=address -lm

.PHONY: all clean

all: primes

clean: 
	rm --force main.o primes.o

primes: primes.o main.o
	$(CC) $(LDFLAGS) -o primes primes.o main.o

primes.o: primes.c primes.h
	$(CC) $(CFLAGS) -o primes.o -c primes.c

main.o: main.c
	$(CC) $(CLFLAGS) -o main.o -c main.c
