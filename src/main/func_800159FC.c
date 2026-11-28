#include "common.h"

extern s8 D_80076278[];
extern u8 D_80091DB4[];
extern s32 func_80014E44();

s16 func_800159FC(s16 a, s16 b) {
    if (b == 1) {
        if (D_80076278[a] < 0) {
            func_80014E44(a, D_80091DB4[a * 0x1810] & 0x7F);
        } else {
            b = 0;
        }
    } else {
        func_80014E44(a, D_80091DB4[a * 0x1810] | 0x80);
    }
    return b;
}
