#include "common.h"

extern s16 D_80070D02[];
extern s32 func_800120DC(s16);
void func_80013F48(s16 a, s32 b) {
    s16 v = b;
    if ((u16)b >= 0x100) v = 0x80;
    D_80070D02[a] = v;
    func_800120DC(a);
}
