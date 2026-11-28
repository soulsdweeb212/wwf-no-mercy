#include "common.h"

/* identical to func_80020E70 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 __osDisableInt(void);
void __osRestoreInt(s32);
extern void *D_80054BF4;

/* Programs the VI framebuffer registers: the origin (arg0), the width (arg1)
 * and the frame type (arg2) of the next VI mode, with interrupts disabled. */
void func_800381F0(s32 arg0, s32 arg1, s16 arg2) {
    s32 temp_a0;

    temp_a0 = __osDisableInt();
    *(s32 *)((u8 *)D_80054BF4 + 0x10) = arg0;
    *(s32 *)((u8 *)D_80054BF4 + 0x14) = arg1;
    *(s16 *)((u8 *)D_80054BF4 + 2) = arg2;
    __osRestoreInt(temp_a0);
}
