#include "common.h"

void func_80003C94(s32 *, s32, void *);
extern u16 D_80045980[];
extern u8 D_80065E60[];

s32 func_80009654(s32 a0, s32 a1) {
    s32 m = 1;
    s32 n;
    for (n = a0 / 10; n > 0; n /= 10) {
        m *= 10;
    }
    if ((a1 & 0x8C0) == 0x80 && m == 1) {
        m = 10;
    }
    return m;
}

void func_8000A470(s32 a0) {
    s32 sp10[4];
    if (a0 < 0) a0 = 0;
    func_80003C94(sp10, D_80045980[a0 % 10], D_80065E60);
}
