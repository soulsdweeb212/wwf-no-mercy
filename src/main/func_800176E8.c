#include "common.h"

extern u16 D_80047B8C[];
extern s32 D_800484E4;
extern s32 D_80076280[];
extern s32 D_80076558[];
extern s32 func_8000367C(s32, s32, s32, s32, s32);
extern void func_80027778(s32, s32);

s32 func_800173C0(s32 a) {
    s32 r = 0;
    s16 v = ((u16)(a - 0x401) < 0x2C) ? D_80047B8C[(s16)a] : a;
    if (v >= 0 && v < 0xB5) {
        r = func_8000367C(v, 0x80, 0x80, 1, -1);
    }
    return r;
}

void func_800176E8(void) {
    u32 i;
    if (D_800484E4 != 0) {
        func_80027778(D_800484E4, 0x1E);
        D_800484E4 = 0;
    }
    for (i = 0; i < 0xB5; i++) {
        func_80027778(D_80076280[i], 2);
    }
    for (i = 0; i < 4; i++) {
        func_80027778(D_80076558[i], 2);
    }
}
