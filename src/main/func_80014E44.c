#include "common.h"

extern u8 D_8004804C;
extern u8 D_80071DB8;
extern u8 D_80091CD8;
extern u8 D_80092048;
extern s32 D_80092DF0;
extern u8 D_80092E08;

void func_80014E44(s16 arg0, u8 arg1) {
    s32 a0;
    s32 v1;
    s32 v1b;
    u32 a2;
    u8 c;

    a2 = 1;
    v1 = arg0 * 0x1810 + 0xDC;
    do {
        *(&D_80091CD8 + v1) = arg1;
        a2 += 1;
        v1 += 0xDC;
    } while (a2 < 28);
    a0 = arg0 * 0x1810;
    if (*(s32 *)((u8 *)&D_80092DF0 + a0) == 0) {
        *(&D_80092E08 + a0) = 0x80;
    }
    *(&D_80092048 + a0) = 0x80;
    a2 = 1;
    c = 0x80;
    v1b = arg0 * 0x1130 + 0xDC;
    a0 += 0xDC;
    do {
        if (*(&D_8004804C + a2) != 0) {
            *(&D_80071DB8 + v1b) = *(&D_80091CD8 + a0);
            v1b += 0xDC;
        } else {
            *(&D_80071DB8 + v1b) = c;
            v1b += 0xDC;
        }
        a2 += 1;
        a0 += 0xDC;
    } while (a2 < 20);
}
