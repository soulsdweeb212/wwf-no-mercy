#include "common.h"

/* identical to func_8002021C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct NwNode2 {
    struct NwNode2 *f0;
    struct NwNode2 *f4;
} NwNode2;

/* Insert node n at the head of list head. */
void func_80033AFC(NwNode2 *n, NwNode2 *head) {
    NwNode2 *prev = head->f0;

    n->f4 = head;
    n->f0 = prev;
    if (head->f0 != NULL) {
        head->f0->f4 = n;
    }
    head->f0 = n;
}

/* Node callback: handle messages 1 and 6 by storing arg2. */

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
} NwAllocHdr;

/* Bump-allocate (arg3 * arg4) bytes, rounded up to 16, from the region described by
 * arg2; returns the block, or NULL when it does not fit. */

/* Copy arg2 bytes from arg0 to arg1. */
