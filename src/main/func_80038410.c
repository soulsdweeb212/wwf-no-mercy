#include "common.h"

/* identical to func_80021090 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 __osDisableInt();
void __osRestoreInt(s32);
extern void *D_80054BF4;

/* Store the framebuffer's +0x24 field and set its +0 status bit 4, with interrupts
 * disabled. */
void func_80038410(f32 arg0) {
    s32 saved;

    saved = __osDisableInt();
    *(f32 *)((u8 *)D_80054BF4 + 0x24) = arg0;
    *(u16 *)((u8 *)D_80054BF4 + 0) = (u16) (*(u16 *)((u8 *)D_80054BF4 + 0) | 4);
    __osRestoreInt(saved);
}
