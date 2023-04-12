CC=clang
CFLAGS=-std=c11 -Wall -pedantic -fsanitize=address
LDFLAGS=-Wall -pedantic -fsanitize=address -lm

all: pagetable

clean: 
	rm --force pagetable.o

pagetable: pagetable.o libmlpt.a
	$(CC) $(LDFLAGS) pagetable.o -L./ -lmlpt -o pagetable

pagetable.o: pagetable.c config.h mlpt.h pg.h
	$(CC) $(CFLAGS) -c pagetable.c

libmlpt.a: libmlpt.a(pagetable.o)
	ranlib libmlpt.a

.PHONY: clean all
