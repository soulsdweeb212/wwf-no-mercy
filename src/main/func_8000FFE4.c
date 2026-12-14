#include "common.h"

/* identical to func_80006D14 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
s32 func_8000093C(s32);
#endif

/* Release the two heap allocations referenced by arg0 (+0xC and +0x10) and clear
 * the pointers. */
void func_8000FFE4(void *arg0) {
#ifdef TARGET_PC
    /* PC: the record is port.h's SceneNode, whose addresses take 8 bytes each. */
    SceneNode *node = arg0;

    if (node->vtx != NULL) {
        func_8000093C(node->vtx);
        node->vtx = NULL;
    }
    if (node->dl != NULL) {
        func_8000093C(node->dl);
        node->dl = NULL;
    }
#else
    s32 a;
    s32 b;

    a = *(s32 *)((s8 *)arg0 + 0xC);
    if (a != 0) {
        func_8000093C(a);
        *(s32 *)((s8 *)arg0 + 0xC) = 0;
    }
    b = *(s32 *)((s8 *)arg0 + 0x10);
    if (b != 0) {
        func_8000093C(b);
        *(s32 *)((s8 *)arg0 + 0x10) = 0;
    }
#endif
}
