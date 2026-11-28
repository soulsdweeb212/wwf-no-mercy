#include "common.h"

/* identical to func_800056CC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern f32 D_800698DC;
extern f32 D_800698E0;
extern f32 D_800698E4;

/* Return the cached camera eye position (X/Y/Z). */
void func_8000E698(f32 *arg0, f32 *arg1, f32 *arg2) {
    *arg0 = D_800698DC;
    *arg1 = D_800698E0;
    *arg2 = D_800698E4;
}
