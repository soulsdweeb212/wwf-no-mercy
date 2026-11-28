#include "common.h"

/* identical to func_800277B0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80036E00(void *, s32, s32);
extern s32 D_800BD930;

/* Post a zero message to the D_800BD930 message queue without waiting. */
void func_80037400(void) {
    func_80036E00(&D_800BD930, 0, 0);
}
