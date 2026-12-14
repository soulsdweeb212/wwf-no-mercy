#include "common.h"

/* identical to func_800015AC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void *work_block_alloc(void);
s32 func_800018A4(void *);

/* Attach the object's scratch/work block (allocating it on first use), record the
 * new mode byte at +0x1B, reset the block's +8, point it back at the object at +4,
 * copy the object's +0x10 into the block's +0x34, then refresh the object. */
void func_80001684(void *object, s8 mode) {
#ifdef TARGET_PC
    /* PC: the records are port.h's SceneNode and WorkBlock, whose addresses take 8 bytes each. */
    SceneNode *node = object;
    WorkBlock *work;

    work = node->work;
    if (work == NULL) {
        work = work_block_alloc();
        node->work = work;
    }
    node->unk1B = mode;
    work->next = NULL;
    work->node = node;
    work->dl = node->dl;
    func_800018A4(node);
#else
    void *work;

    work = *(void **)((s8 *)object + 0x14);
    if (work == NULL) {
        work = work_block_alloc();
        *(void **)((s8 *)object + 0x14) = work;
    }
    *(s8 *)((s8 *)object + 0x1B) = mode;
    *(s32 *)((s8 *)work + 8) = 0;
    *(void **)((s8 *)work + 4) = object;
    *(s32 *)((s8 *)work + 0x34) = (s32) *(s32 *)((s8 *)object + 0x10);
    func_800018A4(object);
#endif
}
