#include "common.h"

s32 func_80008350(u8, s32, s32 *);
extern u8 *D_800F5DEC[];

void func_800E2838_ovl1(s32 arg0, u8 *arg1) {
    s32 a = arg0;
    s32 sp10;
    u8 *p;

    sp10 = 0;
    *arg1 = func_80008350(4, a, &sp10);
    for (p = D_800F5DEC[*arg1]; p[1] != 0; p += 2) {
        arg1[p[0]] = func_80008350(p[1], a, &sp10);
    }
}
