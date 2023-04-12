#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include "tlb.h"
//#include "pagetable.c"
/** Number of sets in tlb */
#define SETS 16

/** Number of ways */
#define NWAYS 4

typedef struct Entry {
    int valid;
    size_t ppn;
    size_t tag;
    int lru;
} entry;

typedef struct Set {
    entry way[NWAYS];
} set;


set tlb[SETS];

void tlb_clear() {
    for (int i = 0; i < SETS; i++) {
        for (int j = 0; j < NWAYS; j++) {
            tlb[i].way[j].valid = 0;
            tlb[i].way[j].lru = 0;
        }
    }
}

int tlb_peek(size_t va) {
    size_t index = va >> POBITS;
    index = index & 15;
    size_t tag = va >> 16;
    
    for (int i = 0; i < NWAYS; i++) {
        if (tlb[index].way[i].valid == 1&& tlb[index].way[i].tag == tag) {
            return tlb[index].way[i].lru;
        }
    }
    return 0;
}

size_t tlb_translate(size_t va) {
    size_t index = va >> POBITS;
    index = index & 0x0F;
    size_t tag = va >> 16;
    for (int i = 0; i < NWAYS; i++) {
        if (tlb[index].way[i].valid == 1 && tlb[index].way[i].tag == tag) {
            if (tlb[index].way[i].lru != 1) {
                for (int j = 0; j < NWAYS; j++) {
                    if (j != i && tlb[index].way[j].valid == 1  && tlb[index].way[j].lru < tlb[index].way[i].lru ) {
                         tlb[index].way[j].lru += 1;
                    }
                }
                tlb[index].way[i].lru = 1;           
            }
             
  //          printf("%d %d %d %d\n", tlb[index].way[0].lru,tlb[index].way[1].lru, tlb[index].way[2].lru, tlb[index].way[3].lru);
            size_t temp_add = tlb[index].way[i].ppn << POBITS;
            int temp_off = va & 0x0FFF;
            temp_add += temp_off;
            return temp_add;
        }
    }
    size_t vag = ((va >> POBITS) << POBITS);
    size_t pa = translate(vag);
    size_t pn = pa >> POBITS;
    int off = va & 0x0FFF;

    if (pa == -1) {
        return -1;
    }   
    
    for (int i = 0; i < NWAYS; i++) {
        if (tlb[index].way[i].valid == 0) {
            tlb[index].way[i].valid = 1;
            tlb[index].way[i].tag = tag;
            tlb[index].way[i].ppn = pn;
            tlb[index].way[i].lru = 1;
            for (int j = 0; j < NWAYS; j++) {
                if (j != i && tlb[index].way[j].valid == 1 ) {
                     tlb[index].way[j].lru += 1;
                }
            }
//            printf("%d %d %d %d\n", tlb[index].way[0].lru,tlb[index].way[1].lru, tlb[index].way[2].lru, tlb[index].way[3].lru);
            return pa + off;
        }
        else if (tlb[index].way[i].lru == 4 && tlb[index].way[i].valid == 1){
            tlb[index].way[i].valid = 1;
            tlb[index].way[i].tag = tag;
            tlb[index].way[i].ppn = pn; 
            for (int j = 0; j < NWAYS; j++) {
                if (j != i && tlb[index].way[j].valid == 1  && tlb[index].way[j].lru < tlb[index].way[i].lru ) {
                     tlb[index].way[j].lru += 1;
                }
            }
            tlb[index].way[i].lru = 1;
            return pa + off;
        }
    }

    return pa + off; 
}

/**size_t translate(size_t va) {
    return va < 0x1234000 ? va + 0x20000 : -1;
}


int main(int argc, char *argv[]) {
    tlb_clear();
    assert(tlb_peek(0) == 0);
    assert(tlb_translate(0) == 0x20000);
    assert(tlb_peek(0) == 1);
    //printf("Translate output: %x\n",tlb_translate(0x200));
    assert(tlb_translate(0x200) == 0x20200);
    assert(tlb_peek(0) == 1);
    assert(tlb_peek(0x200) == 1);
    assert(tlb_translate(0x1200) == 0x21200);
    assert(tlb_translate(0x5200) == 0x25200);
    assert(tlb_translate(0x8200) == 0x28200);
    assert(tlb_translate(0x2200) == 0x22200);
    assert(tlb_peek(0x1000) == 1);
    assert(tlb_peek(0x5000) == 1);
    assert(tlb_peek(0x8000) == 1);
    assert(tlb_peek(0x2000) == 1);
    assert(tlb_peek(0x0000) == 1);
    assert(tlb_translate(0x101200) == 0x121200);
    assert(tlb_translate(0x801200) == 0x821200);
    assert(tlb_translate(0x301200) == 0x321200);
    assert(tlb_translate(0x501200) == 0x521200);
    assert(tlb_translate(0xA01200) == 0xA21200);
    assert(tlb_translate(0xA0001200) == -1);
    assert(tlb_peek(0x001200) == 0);
    assert(tlb_peek(0x101200) == 0);
    assert(tlb_peek(0x301200) == 3);
    assert(tlb_peek(0x501200) == 2);
    assert(tlb_peek(0x801200) == 4);
    assert(tlb_peek(0xA01200) == 1);
    //printf("%x\n", tlb_translate(0x301200));
    assert(tlb_translate(0x301800) == 0x321800);
    assert(tlb_peek(0x001000) == 0);
    assert(tlb_peek(0x101000) == 0);
    assert(tlb_peek(0x301000) == 1);
    assert(tlb_peek(0x501000) == 3);
    assert(tlb_peek(0x801000) == 4);
    assert(tlb_peek(0xA01000) == 2);
}
*/
