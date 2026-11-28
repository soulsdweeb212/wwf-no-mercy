#include "common.h"

/* identical to func_800056CC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern f32 D_800698D0;
extern f32 D_800698D4;
extern f32 D_800698D8;

/* Return the cached camera eye position (X/Y/Z). */
void func_8000E670(f32 *arg0, f32 *arg1, f32 *arg2) {
    *arg0 = D_800698D0;
    *arg1 = D_800698D4;
    *arg2 = D_800698D8;
}
