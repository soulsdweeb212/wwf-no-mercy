#include "common.h"

/* identical to func_80028160 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 __osDisableInt();
void __osRestoreInt(s32);
extern s32 D_80054B00;

/* Set the bits of arg0 in D_80054B00, with interrupts disabled. */
void func_8003D0D0(s32 arg0) {
    s32 saved;

    saved = __osDisableInt();
    D_80054B00 |= arg0;
    __osRestoreInt(saved);
}
