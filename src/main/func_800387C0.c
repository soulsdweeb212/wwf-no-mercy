#include "common.h"

/* identical to func_80021130 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern s32 func_80027380(void);
extern void *__osViCurr;
extern void *D_80054BF4;

/* Read the current VI framebuffer's +4 field with interrupts disabled. */
s32 func_80020DF0(void) {
    s32 temp;
    s32 val;

    temp = __osDisableInt();
    val = *(s32 *)((u8 *)__osViCurr + 4);
    __osRestoreInt(temp);
    return val;
}

/* Update arg0's +4 field from the hardware status; return the retrace bit (bit 8). */
s32 func_80020DA0(void *arg0) {
    u32 v;
    s32 a0;

    v = func_80027380();
    a0 = (v >> 8) & 1;
    if (v & 0x80) {
        *(s32 *)((u8 *)arg0 + 4) = (*(s32 *)((u8 *)arg0 + 4) | a0) & ~2;
    }
    return a0;
}

/* Point the pending VI framebuffer at arg0, mark it ready and copy its +4 field. */
void func_80020ED0(void *arg0) {
    s32 temp;
    void *p;
    void *a1;

    temp = __osDisableInt();
    p = D_80054BF4;
    *(void **)((u8 *)p + 8) = arg0;
    a1 = *(void **)((u8 *)p + 8);
    *(s16 *)((u8 *)p + 0) = 1;
    *(s32 *)((u8 *)p + 0xC) = *(s32 *)((u8 *)a1 + 4);
    __osRestoreInt(temp);
}

/* Set or clear bit 0x20 of the pending VI framebuffer's status, with interrupts off. */
void func_800387C0(s32 enable) {
    s32 temp;
    u16 *p;
    u16 v;

    temp = __osDisableInt();
    if (enable & 0xFF) {
        p = D_80054BF4;
        v = *p | 0x20;
    } else {
        p = D_80054BF4;
        v = *p & 0xFFDF;
    }
    *p = v;
    __osRestoreInt(temp);
}
