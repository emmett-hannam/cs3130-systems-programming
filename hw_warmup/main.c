
#include <stdio.h>
#include <stdlib.h>
#include "primes.h"

int main(int argc, char* argv[]) {
        if (argc > 1) {
                unsigned long x = 0;
                int i;
                for (i = 1; i < argc; i++) {
                        x = atoi(argv[i]);
                        pprime(x);
                }
        }
        else {
                char *num = (char*) malloc(4096);

                while(fgets(num, sizeof num, stdin) != NULL) {
                        pprime((unsigned long) atoi(num));
                }

                free(num);
        }
}
