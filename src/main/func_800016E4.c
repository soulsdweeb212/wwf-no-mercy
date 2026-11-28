#include "common.h"

/* identical to func_8000160C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void *work_block_alloc();

/* Allocate a new scratch block, attach arg0 as its owner (+4), and append it to the
 * end of arg0's work-block chain (linked through +8). */
void *func_800016E4(void *arg0) {
    void *block;
    void *tail;

    block = work_block_alloc();
    *(void **)((s8 *)block + 4) = arg0;
    tail = *(void **)((s8 *)arg0 + 0x14);
    if (*(s32 *)((s8 *)tail + 8) != 0) {
        do {
            tail = *(void **)((s8 *)tail + 8);
        } while (*(s32 *)((s8 *)tail + 8) != 0);
    }
    *(void **)((s8 *)tail + 8) = block;
    return block;
}
