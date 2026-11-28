#include "common.h"

/* identical to func_80001660 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void *work_block_alloc();

/* Allocate a new scratch block, attach arg0 as its owner, and push it onto the head
 * of arg0's work-block chain (+0x14). */
void func_80001738(void *arg0) {
    void *block;

    block = work_block_alloc();
    *(void **)((s8 *)block + 4) = arg0;
    *(void **)((s8 *)block + 8) = (void *) *(void **)((s8 *)arg0 + 0x14);
    *(void **)((s8 *)arg0 + 0x14) = block;
}
