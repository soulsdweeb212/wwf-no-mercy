#include "common.h"

/* identical to func_800015AC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void *work_block_alloc(void);
s32 func_800018A4(void *);

/* func_80001684 - name: setFirstWorkBlock(object, mode)
 *
 * Gives a drawable object its first work block and fills it in. A work block is the 0xB8-byte record that the
 * renderer draws as one mesh (layout in func_800016E4; there is room for 900, made by func_80001340).
 *   - A block is taken only if the object has none yet (+0x14; work_block_alloc).
 *   - object +0x1B = mode; block +0x08 (next block) = 0; block +0x04 (owner) = object.
 *   - block +0x34 (the display list to call) = object +0x10.
 *   - Then func_800018A4 works out the centre of each block's vertices (func_800017D0), which the game likely uses
 *     to sort meshes by distance (inferred).
 * Usually followed by func_8000161C, which puts the object on the list of things to draw. */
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
