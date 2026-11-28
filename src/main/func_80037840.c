#include "common.h"

/* identical to func_800281A0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s32 D_800389A0;
extern u8 D_80064AC0[];
extern u8 D_80073E98[];
extern u8 D_80070A98;

extern s32 D_800537C8;
extern void *D_800537D0;

s32 func_8001C890(void *, void *, s32);
s32 func_8001C990(void *, void *, s32);
s32 func_8001CAC0(void *, s32, s32);
s32 __osDisableInt(void);
void func_8003CDDC(s32 *, s32);
void __osRestoreInt(s32);

/* Lazily initialize the two message queues, then block waiting on the audio queue. */
void func_80027F54(void);

/* Mark the current thread stopped (state 2) and enqueue it on the runnable list. */
void func_80037840(void) {
    s32 s;
    s32 v;

    s = __osDisableInt();
    v = 2;
    *(s16 *)((u8 *)D_800537D0 + 0x10) = v;
    func_8003CDDC(&D_800537C8, v);
    __osRestoreInt(s);
}

/* Report whether the PI is busy. */

/* 64-bit multiply-accumulate: (arg0*arg2) + (arg1*arg3), returning the low word of
 * the sum plus the high word of the product. */
