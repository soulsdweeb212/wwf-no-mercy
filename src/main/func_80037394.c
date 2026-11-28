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


u32 osGetCount();
extern u32 D_80091C80;
extern u32 D_800A1120;
extern u32 D_800A1124;


void __osSetCompare(u32, u32);
extern u32 __osTimerCounter;

