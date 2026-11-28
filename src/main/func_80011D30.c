#include "common.h"

extern f64 D_80055BA0, D_80055BA8, D_80055BB0, D_80055BB8;
extern s32 D_8006A224;

f32 func_80011270(f32 x) {
    f64 d = x;
    if (d >= 0.0) {
        if (d > D_80055BA0) {
            do {
                x = d - D_80055BA8;
                d = x;
            } while (d > D_80055BA0);
        }
    } else if (d <= D_80055BB0) {
        d = x;
        do {
            x = d + D_80055BB8;
            d = x;
        } while (d <= D_80055BB0);
    }
    return x;
}

s32 func_80011D30(s16 i) {
    s32 off = i * 0x24 + 0xFFF98D7C;
    return D_8006A224 + off + 0x14;
}
