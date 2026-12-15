#include "common.h"

/* identical to func_80001544 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80060BA0 */
extern s32 D_80060BA0[];
#endif
extern s16 D_800619B2;
extern u8 *D_80046858;
extern s16 D_80047060;

void func_8001C0F0(void *, s32, s32, f32);
void initIdentityMatrix4x4(void *);

/* Initializes a transform node: stores the type, clears the head fields, sets
 * the position (arg2/arg3/arg4) and builds its two identity matrices. */
void initializeTransformNode(void *arg0, u8 arg1, s32 arg2, s32 arg3, f32 arg4);

/* func_8000161C - name: addToDrawList(object)
 *
 * Puts an object's first work block (+0x14) on the list of things to draw, D_80060BA0 (D_800619B2 entries), unless
 * it is there already. Each frame the render thread's set-up (func_80002730) walks that list to choose the meshes it
 * sends (D_80061D40). func_80001340 empties the list (D_800619B2 = 0). */
void func_8000161C(void *arg0) {
#ifdef TARGET_PC
    /* PC: the node is port.h's SceneNode, and its +0x14 value is the address of a work block. */
    WorkBlock *v = ((SceneNode *)arg0)->work;
#else
    s32 v = *(s32 *)((u8 *)arg0 + 0x14);
#endif
    u32 i;

    for (i = 0; i < D_800619B2; i++) {
        if (D_80060BA0[i] == v) {
            return;
        }
    }
    D_80060BA0[D_800619B2] = v;
    D_800619B2++;
}

/* Appends a zeroed 0xB8-byte record to the D_80046858 table. */
