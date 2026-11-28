#include "common.h"

/* identical to func_80013F8C (matched), with its names changed by decompdecomp */
extern s16 D_80070D0A[];
extern u8 D_8007626C[];
extern s16 D_80070D00[];
extern s32 func_800120DC(s16, s32);
extern s32 func_8000CA18(s16, s16, s16);
s16 func_80013FBC(s16 a) { return D_80070D0A[a]; }
u8 func_80013FA4(s16 a) { return D_8007626C[a]; }
void func_80013F48(s16 a, s16 b) {
    s16 v = b;
    s32 t = (u16)b < 0x100;
    if (!t) v = 0x80;
    D_80070D00[a + 0] = 0;
    ((s16 *)((char *)D_80070D00 + 2))[a] = v;
    func_800120DC(a, t);
}
void func_80013FD4(s16 a, s16 b, s16 c) { func_8000CA18(a, b, c); }
