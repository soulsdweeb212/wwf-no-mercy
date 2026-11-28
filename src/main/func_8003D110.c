#include "common.h"

/* identical to func_80028110 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 __osDisableInt();
void __osRestoreInt(s32);
extern s32 D_80054B00;

/* Clear the bits of arg0 in D_80054B00 (always leaving bits 0 and 0x400 set), with
 * interrupts disabled. */
void func_8003D110(s32 arg0) {
    s32 saved;

    saved = __osDisableInt();
    D_80054B00 &= ~arg0 | 0x401;
    __osRestoreInt(saved);
}
