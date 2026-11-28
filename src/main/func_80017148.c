#include "common.h"

extern s16 D_80076264[];
extern s8 D_80076588[];
extern u16 D_80047B8C[];
extern s32 D_800484E4;
extern s32 D_80076280[];
extern s32 D_80076558[];
extern s32 func_8000367C(s32, s32, s32, s32, s32);
extern void func_80027778(s32, s32);

void func_80017148(s16 a, s16 b) {
    D_80076264[a] = b;
}

void func_80017160(s16 a, s16 b) {
    if (b < 0x14) {
        D_80076588[a] = b;
    }
}

s32 func_800173C0(s16 a) {
    s32 r = 0;
    s16 v;
    if ((u16)(a - 0x401) < 0x2C) {
        v = D_80047B8C[a];
    } else {
        v = a;
    }
    if (v >= 0 && v < 0xB5) {
        r = func_8000367C(v, 0x80, 0x80, 1, -1);
    }
    return r;
}

void func_800176E8(void) {
    u32 i;
    s32 *p;
    if (D_800484E4 != 0) {
        func_80027778(D_800484E4, 0x1E);
        D_800484E4 = 0;
    }
    i = 0;
    p = D_80076280;
    do {
        func_80027778(*p++, 2);
        i++;
    } while (i < 0xB5);
    i = 0;
    p = D_80076558;
    do {
        func_80027778(*p++, 2);
        i++;
    } while (i < 4);
}
