#include "primes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int isprime(unsigned long number) {
        if (number == 0 || number == 1) {
                return 1;
        }
        int i;
        for (i = 2; i < number/2+1; i++) {
                if (number%i == 0) { return 0; }
        }
        return 1;
}

unsigned long nextprime(unsigned long number) {
        unsigned long y = number + 1;
        if (number == 0) {
                return 1;
        }
        if (number == 1) {
                return 2;
        }
        int i;
        for (i = 2; i < y/2+1; i++) {
                if (y%i==0) {
                        return nextprime(y);
                }
        }
        return y;
}

void pprime(unsigned long number) {
        if (isprime(number)) {
                printf("%lu is prime\n", number);
        }
        else {
                unsigned long num = nextprime(number);
                printf("%lu is not prime, but %lu is\n", number, num);
        }
}

