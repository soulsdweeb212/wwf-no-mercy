#include "common.h"

extern s32 D_800537B0;
extern u8 D_8008E730[];
extern u8 D_800BD930[];
s32 func_80036B60(void *, void *, s32);
s32 func_80036CD0(void *, void *, s32);
s32 func_80036E00(void *, s32, s32);

void func_80037394(void) {
    s32 sp10;

    if (D_800537B0 == 0) {
        D_800537B0 = 1;
        func_80036B60(D_8008E730 + 0x2F200, D_8008E730, 1);
        func_80036E00(D_800BD930, 0, 0);
    }
    func_80036CD0(D_8008E730 + 0x2F200, &sp10, 1);
}

typedef struct { s32 a; s32 b; } P36;
extern P36 D_800A9848[];
extern s32 D_800537A0;
extern s32 D_80054AFC;
s32 __osDisableInt();
void __osRestoreInt(s32);

void func_80036F30(s32 arg0, s32 arg1, s32 arg2) {
    s32 s;
    P36 *p = &D_800A9848[arg0];

    s = __osDisableInt();
    p->a = arg1;
    p->b = arg2;
    if (arg0 == 0xE) {
        if (D_80054AFC != 0 && D_800537A0 == 0) {
            func_80036E00((void *)arg1, arg2, 0);
        }
        D_800537A0 = 1;
    }
    __osRestoreInt(s);
}

u32 osGetCount();
extern u32 D_80091C80;
extern u32 D_800A1120;
extern u32 D_800A1124;

u64 func_80037890(void) {
    s32 s;
    u32 t;
    u32 hi, lo;

    s = __osDisableInt();
    t = osGetCount() - D_80091C80;
    hi = D_800A1120;
    lo = D_800A1124;
    __osRestoreInt(s);
    return (((u64)hi << 32) | lo) + t;
}

void __osSetCompare(u32, u32);
extern u32 __osTimerCounter;

void __osSetTimerIntr(u64 arg0) {
    s32 s;
    u64 t;

    if (arg0 < 0x1D4) {
        arg0 = 0x1D4;
    }
    s = __osDisableInt();
    t = osGetCount();
    __osTimerCounter = t;
    __osSetCompare((u32)(arg0 + t), t);
    __osRestoreInt(s);
}
