#include "common.h"

/* identical to func_800210E0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 __osDisableInt();
void __osRestoreInt(s32);
extern void *D_80054BF4;

/* Store the framebuffer's +4 field and set its +0 status bit 0x10, with interrupts
 * disabled. */
void func_80038460(s32 arg0) {
    s32 saved;

    saved = __osDisableInt();
    *(s32 *)((u8 *)D_80054BF4 + 4) = arg0;
    *(u16 *)((u8 *)D_80054BF4 + 0) = (u16) (*(u16 *)((u8 *)D_80054BF4 + 0) | 0x10);
    __osRestoreInt(saved);
}
