#include "common.h"

/* identical to func_80004F80 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_8000C8CC(void *, s16, s16);
void func_8000E784(void *, s32);

/* func_8000CA18: gives the model part arg0 (func_8000C398.c) the texture arg1 and the palette arg2 (func_8000C8CC) and
 * writes its textured material list (func_8000E784, mode 0). Suggested name: setPartTexture(part, texId, palId).
 * 13 functions call it: 9 in main (func_8001B548, func_8001C62C, ...), 3 in overlay 4 and func_80146180_ovl3.
 * (The comments and declarations after the function belong to no code of this file.) */
void func_8000CA18(void *arg0, s16 arg1, s16 arg2) {
    func_8000C8CC(arg0, arg1, arg2);
    func_8000E784(arg0, 0);
}

void initializeTransformNode(void *, s8, s32, f32, f32);

/* Initialize a transform node and clear its descriptor. */

s32 func_80014140(s32, s16, s16, s16, s16, s16);
extern s32 D_800482D4;

/* Forward five parameters to func_80014140 with the current context D_800482D4. */

extern s32 D_80147000;
extern s32 D_8017F400;
extern s32 D_801B7800;

/* Clear three 0x38400-word buffers. */
