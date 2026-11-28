#include "common.h"

extern s16 D_80070D02[];
extern s32 func_800120DC(s16, s32);
extern s32 func_8000CA18(s32, s16, s16);
void func_80013F48(s16 a, s16 b) {
    s16 v = b;
    s32 t = (u16)b < 0x100;
    if (!t) v = 0x80;
    D_80070D02[a] = v;
    func_800120DC(a, t);
}
void func_80013FD4(s32 a, s16 b, s16 c) { func_8000CA18(a, b, c); }
