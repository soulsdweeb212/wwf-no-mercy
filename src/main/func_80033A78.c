#include "common.h"

/* identical to func_80020190 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
typedef struct NwNode2 {
    struct NwNode2 *f0;
    struct NwNode2 *f4;
} NwNode2;

/* Insert node n at the head of list head. */
void func_8002021C(NwNode2 *n, NwNode2 *head);

/* Node callback: handle messages 1 and 6 by storing arg2. */
s32 func_80033A78(void *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 1:
        *(s32 *)arg0 = arg2;
        break;
    case 6:
        *(s32 *)((u8 *)arg0 + 0x14) = arg2;
        break;
    }
    return 0;
}

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
} NwAllocHdr;

/* Bump-allocate (arg3 * arg4) bytes, rounded up to 16, from the region described by
 * arg2; returns the block, or NULL when it does not fit. */

/* Copy arg2 bytes from arg0 to arg1. */
