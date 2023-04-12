#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include "mlpt.h"
#include "config.h"
#include "pg.h"

/** FS = all ones for size_t value*/
#define FS  0xFFFFFFFFFFFFFFFF

size_t ptbr;


int main() {
    test();
}


void page_allocate(size_t va) {
    if (! ptbr) {
        ptbr = create_page(ptbr);
    }

    if (translate(va) != FS) {
        return;
    }

    size_t *temp_point = (size_t *)(ptbr);

    for (int level = 1; level <= LEVELS; level += 1) {
        temp_point = (size_t *)((size_t)temp_point + shift(va, level));
        if (! exist(*temp_point)) {
            *temp_point = create_page(*temp_point);
            if (! *temp_point) {
                return;
            }
            *temp_point = validate(*temp_point);
        }
        temp_point = (size_t *)isolate_off(*temp_point);
    }
    size_t off = create_and(POBITS) & va;
    temp_point = (size_t *)((size_t)temp_point + off);
}

size_t translate(size_t va) {
    if (! ptbr) {
        return FS;
    }

    size_t *temp_point = (size_t *)(ptbr);

    for (int level = 1; level <= LEVELS; level += 1) {
        temp_point = (size_t *)((size_t)temp_point + shift(va, level));
        if (! exist(*temp_point)) {
            return FS;
        }
        temp_point = (size_t *)isolate_off(*temp_point);
    }

    size_t pa = create_and(POBITS) & va;
    pa = (size_t)temp_point + pa;
    return pa;
}

int deallocate(size_t va) {
    if (! ptbr) {
        return 0;
    }

    size_t *temp_point = (size_t *)(ptbr);

    for (int level = 1; level <= LEVELS; level += 1) {
        temp_point = (size_t *)((size_t)temp_point + shift(va, level));
        if (! exist(*temp_point)) {
            return 0;
        }
        temp_point = (size_t *)isolate_off(*temp_point);
    }

    *temp_point = 0;
    free(temp_point);
    
    return 1;
}

/*
All methods below are helper methods that have respective descriptions in the pg.h file
*/

size_t isolate_off(size_t t) {
    return t & (~ create_and(POBITS));
}

size_t validate(size_t t) {
    return t + 1;
}

int exist(size_t pa) {
    return pa & 0x01;
}

size_t create_page(size_t pa) {
    size_t size = (1 << POBITS);
    int i = posix_memalign((void **)& pa, size, size);
    if (i) {
        return 0;
    }
    memset((void *)pa, 0, size);
    return pa;
}

size_t shift(size_t t_shift, int l) {
    size_t band = create_and(POBITS - 3);
    band = band << 3;
    int t = (POBITS - 3) * (LEVELS - l) + POBITS - 3;
    size_t r = t_shift >> t;
    return r & band;
}

size_t create_and(int n) {
    size_t isolate_and = 0x1;
    for (int i = 1; i < n; i += 1) {
        isolate_and = isolate_and << 1;
        isolate_and = isolate_and + 1;
    }
    return isolate_and;
}
              
void test() {
    assert(ptbr == 0);
    page_allocate(0x456789abcdef);
    assert(ptbr != 0);
    page_allocate(0x456789abcd00);
    int *p1 = (int *)translate(0x456789abcd00);
    *p1 = 0xaabbccdd;
    short *p2 = (short *)translate(0x456789abcd02);
    printf("%04hx\n", *p2); // prints "aabb\n"
    assert(translate(0x456789ab0000) == 0xFFFFFFFFFFFFFFFF);
    page_allocate(0x456789ab0000);
    assert(translate(0x456789ab0000) != 0xFFFFFFFFFFFFFFFF);
    page_allocate(0x456780000000);
}
