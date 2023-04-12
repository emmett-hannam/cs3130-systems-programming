#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "mlpt.h"
#include "config.h"

void create_page(size_t n, size_t s);
size_t shif(size_t pn);
size_t shift(size_t va, int l);
int exist(size_t *t);

size_t ptbr = 0;

int main() {
    assert(ptbr == 0);
    printf("First\n");

    page_allocate(0x456789abcdef);
    assert(ptbr != 0);
    printf("Second\n");

    //page_allocate(0x456789abcd00);
    //int *p1 = (int *)translate(0x456789abcd00);
    //*p1 = 0xaabbccdd;

    //short *p2 = (short *)translate(0x456789abcd02);
    //printf("%04hx\n", *p2); // prints "aabb\n"

    //assert(translate(0x456789ab0000) == 0xFFFFFFFFFFFFFFFF);
    printf("Third\n");

    //page_allocate(0x456789ab0000);

    //assert(translate(0x456789ab0000) != 0xFFFFFFFFFFFFFFFF);
    printf("Fourth\n");

    //page_allocate(0x456780000000);
}

size_t translate(size_t va) {
    size_t *t = (size_t *)ptbr;

    if (ptbr == 0) {
         return 0x11111111;
    }

    for (int i = 1; i <= LEVELS; i++) {
        t = *t + shift(va, i);
        if (!exist(*t)) {
            return 0x11111111;
        }
    }
    return (size_t)t;
}

void page_allocate(size_t va) {
    size_t size = (1 << POBITS);
    if (!ptbr) {
        create_page(ptbr, size);
    }
    if (!translate(va)) {
        return;
    }

    size_t *t = (size_t *)ptbr;

    for (int i = 1; i <= LEVELS; i++) {
        t = *t + shift(va, i);
        if (!exist(*t)) {
            create_page((size_t)t, size);
            *t = shif(t);
        }

    }
}

int exist(size_t *t) {
    return *t & 0x1;
}

void create_page(size_t n, size_t s) {
    posix_memalign((void **)&n, s, s);
    size_t *l = (size_t *)n;
    for (int i = 0; i < s; i++ ) {
        l = l + 1;
        *l = 0x00;
    }
}

size_t shif(size_t pn) {
    return (pn << POBITS) + 1;
}

size_t shift(size_t va, int l) {
    size_t f = 0x1;
    f = f << (POBITS - 1);
    f = f << (POBITS*(LEVELS-l));
    f = va & f;
    f = f >> (POBITS*(LEVELS-l));
    return f;
}
