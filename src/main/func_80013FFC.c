#include "common.h"

extern s8 D_80076278[];
extern u8 D_80091DB4[];
extern s32 func_80014E44();

s16 func_800159FC(s16 a, s16 b) {
    if (b == 1) {
        if (D_80076278[a] >= 0) {
            b = 0;
        } else {
            func_80014E44(a, D_80091DB4[a * 0x1810] & 0x7F);
        }
    } else {
        func_80014E44(a, D_80091DB4[a * 0x1810] | 0x80);
    }
    return b;
}

typedef struct { u8 flags; u8 pad[0x26f]; } E13FFC;
extern E13FFC D_800A8BD4[];
extern f32 D_80076CC0[];
extern f32 D_80076CD0[];
extern s16 D_80076CE0[];
extern s16 D_80076CE8[];

void func_80013FFC(s16 a, f32 b, s16 c) {
    if (D_800A8BD4[a].flags & 2) {
        D_800A8BD4[a].flags |= 4;
        D_80076CD0[a] = b;
        D_80076CE0[a] = c;
        D_80076CE8[a] = c;
        if (D_80076CD0[a] > 0.0f) {
            D_80076CC0[a] = 0.0f;
        } else {
            D_80076CC0[a] = 1.0f;
        }
    }
}
