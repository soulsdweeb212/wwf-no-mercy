#include "common.h"

/* identical to func_8000160C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void *work_block_alloc();

/* func_800016E4: takes a new work block and appends it to the end of an object's chain of work blocks. Suggested
 * name: appendWorkBlock(owner).
 *
 *     block = work_block_alloc();        the next of the 0xB8-byte records at D_80060B90, counted by D_800619B0
 *     block->owner (+0x04) = owner;
 *     tail = owner->chain (+0x14);  while (tail->next (+0x08) != NULL) tail = tail->next;
 *     tail->next = block;  return block;
 *
 * The chain must already have its first block (func_80001684 or func_80001738 gives it one): with +0x14 NULL the walk
 * would read through a NULL pointer. The new block's next is 0 because work_block_alloc clears it. The blocks are
 * the meshes that func_800028B4 draws (key, owner, next, vertex count and first vertex at +0x2C, vertices +0x30, list
 * +0x34, two matrices from +0x38); func_80001340 allocates room for 900 of them (0x286E0 bytes). The only caller,
 * func_8000D284, calls it twice: its C passes no argument the first time, but a0 still holds func_8000D284's own
 * first argument there, the same object it passes the second time. */
void *func_800016E4(void *arg0) {
#ifdef TARGET_PC
    /* PC: the records are port.h's SceneNode and WorkBlock, whose addresses take 8 bytes each. */
    SceneNode *node = arg0;
    WorkBlock *block;
    WorkBlock *tail;

    block = work_block_alloc();
    block->node = node;
    tail = node->work;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = block;
    return block;
#else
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
#endif
}
