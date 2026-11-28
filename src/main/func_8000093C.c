#include "common.h"

typedef struct H { struct H *next; s32 size; unsigned long long magic; } H;
extern H *D_800435F0;
extern s32 D_800A945C;

void func_8000093C(H *arg0) {
    H *blk;
    H *n;
    H *b;
    if (arg0 != NULL) {
        blk = arg0 - 1;
        if (blk->magic == 0xCAFE4ABEULL) {
            b = D_800435F0;
            while (!(b < blk && blk < b->next)) {
                if (b >= b->next && (b < blk || blk < b->next)) {
                    break;
                }
                b = b->next;
            }
            if (blk + blk->size == b->next) {
                blk->size += b->next->size;
                b->next->size = 0;
                blk->next = b->next->next;
                b->next->next = 0;
                n = b->next;
                n->magic = 0xBABEBACAULL;
            } else {
                blk->next = b->next;
            }
            if (b + b->size == blk) {
                b->size += blk->size;
                blk->size = 0;
                b->next = blk->next;
                blk->next = 0;
                blk->magic = 0xBABEBACAULL;
            } else {
                b->next = blk;
                blk->magic = 0xBABEFACEULL;
            }
            D_800435F0 = b;
            D_800A945C -= 1;
        }
    }
}
