#include "common.h"

typedef struct H { struct H *next; s32 size; unsigned long long magic; } H;
extern H *D_800435F0;
extern s32 D_800A945C;

/* func_8000093C: frees a block of the game's heap (func_800007D4 says how the heap is laid out). Suggested name:
 * heapFree(ptr).
 * ptr is the address func_800007D4 returned; the header is the 16 bytes before it. NULL is ignored, and so is a block
 * whose header lacks the in-use magic 0xCAFE4ABE, such as one freed twice. The block goes back into the free list at
 * its place by address and is merged with a free block right after it and right before it; a header that a merge
 * swallows gets the magic 0xBABEBACA, a block that stays on its own 0xBABEFACE. D_800435F0, where the next search
 * starts, becomes the free block before it. D_800A945C, the count of blocks in use, goes down by one.
 * 81 functions call it: 36 in main and the rest in overlays 1, 3, 4 and 5. */
#ifdef TARGET_PC
/* PC: the port's heap (port_heap_alloc in port.h). As on N64, NULL is ignored, and D_800A945C counts one block fewer.
 * The N64 code also ignores a block whose header lacks the magic 0xCAFE4ABE, such as one freed twice; port_heap_free
 * cannot tell, and AddressSanitizer (the port's asan preset) reports such a free. */
void func_8000093C(void *arg0) {
    if (arg0 != NULL) {
        port_heap_free(arg0);
        D_800A945C -= 1;
    }
}
#else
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
#endif
