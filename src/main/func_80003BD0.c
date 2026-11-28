#include "common.h"

typedef struct { s32 a, b, c, d; } S80003BD0;
extern u32 *D_80062C10;
extern u32 *D_80062C14;
extern char D_1BD150[];

void func_80003BD0(S80003BD0 *arg0, u16 arg1) {
    u32 *p;
    u32 f;
    if (arg1 == 0 || arg1 > 0x4C02) {
        for (;;) {}
    }
    arg1 = arg1 - 1;
    p = D_80062C10 + arg1;
    f = p[0];
    arg0->a = f;
    arg0->b = p[1];
    arg0->a &= ~1;
    arg0->b &= ~1;
    arg0->a += (s32)D_1BD150;
    arg0->b += (s32)D_1BD150;
    arg0->c = D_80062C14[arg1];
    if (f & 1) {
        arg0->d = arg0->b - arg0->a;
    } else {
        arg0->d = 0;
    }
}
