#include "common.h"

s32 func_800007D4();

void func_8000C314(s32 *p, s16 a1, s16 a2, s16 a3) {
    s32 t = a1 << 4;
    s32 v = func_800007D4(t + (a2 / 2 + 5 + a3) * 8);
    p[4] = v;
    p[5] = v;
    v += t;
    p[6] = v;
    p[7] = v + a3 * 8;
}
