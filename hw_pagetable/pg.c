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
}

size_t translate(size_t va) {
    if (!ptbr)  
        return FS;
    size_t *pt = (size_t *)(ptbr);

    for (int i = 1; i <= LEVELS; i += 1) {
        pt = translate_cycle_num(pt, va, i);
        if (!pt)
            return FS;
    }
    size_t off = create_and(POBITS) & va;
    return (size_t)pt + off;
}

size_t *translate_cycle_num(size_t *pt, size_t va, int i) {
    pt = (size_t *)((size_t)pt + shift(va, i));
    if (d_exist(*pt))
        return 0;
    pt = isolate_off(*pt);
    return pt;
}

void page_allocate(size_t va) {
    if (! ptbr) 
        ptbr = create_page(ptbr);
    if (translate(va) != FS) 
        return;
    size_t *pt = (size_t *)(ptbr);
    for (int i = 1; i <= LEVELS; i += 1)
        if (allocate_cycle_num(pt, va, i)) 
            return;
    pt = final_pointer(va, *pt);
}

size_t *final_pointer(size_t va, size_t pt) {
    size_t off = create_and(POBITS) & va;
    return (size_t *)(pt + off);
}

int allocate_cycle_num(size_t *pt, size_t va, int i) {
    pt = shift_point(*pt, va, i);
    if (d_exist(*pt)) {
        *pt = create_page(*pt);
        if (! *pt)
            return 1;
        *pt += 1;
    }
    pt = isolate_off(*pt);
    return 0;
}

size_t *shift_point(size_t pt, size_t va, int level) {
    return (size_t *)((size_t)pt + shift(va, level));
}

int d_exist(size_t t) {
    return !(t & 0x1);
}

size_t *isolate_off(size_t t) {
    return (size_t *)(t & (~ create_and(POBITS)));
}

size_t create_page(size_t pa) {
    size_t size = (1 << POBITS);
    int i = posix_memalign((void **)& pa, size, size);
    if (i)
        return 0;
    memset((void *)pa, 0, size);
    return pa;
}

size_t shift(size_t t_shift, int l) {
    size_t band = create_and(POBITS - 3);
    band = band << 3;
    int t = (POBITS - 3) * (LEVELS - l) + POBITS - 3;
    return (t_shift >> t) & band;
}

size_t create_and(int n) {
    size_t band = 0x1;
    for (int i = 1; i < n; i += 1)
        band = (band << 1) + 1;

    return band;
}
