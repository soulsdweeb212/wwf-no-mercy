#include "common.h"

s32 func_8002782C(s32);
void func_800271E8(s32, s16);
void func_80027884(s32, s16);
extern s32 D_80043620;
extern s16 D_80043624;
extern s16 D_80043626;
extern s16 D_80062C04;
extern s16 D_80062C06;

s32 func_8000390C(void) {
    if (func_8002782C(D_80043620) == 0) {
        D_80043620 = 0;
        return 0;
    }
    return 1;
}

void func_80003944(s8 a) {
    s32 t;
    if (D_80043626 == 0) {
        t = a;
        if (t >= 0) {
            t <<= 8;
            D_80062C04 = t;
            if (t != 0) {
                D_80062C04 = t | 0xFF;
            }
            func_800271E8(2, D_80062C04);
        }
    }
}

void func_800039BC(s16 a) {
    s16 v = a;
    if (D_80043626 == 0) {
        if (a <= 0) {
            D_80043624 = 0x100;
            v = 0;
        } else if (a >= 0x101) {
            v = 0x100;
        }
        if (v != D_80043624) {
            D_80043624 = v;
            func_80027884(D_80043620, v);
        }
    }
}

void func_80003A38(s8 a) {
    s32 t;
    if (D_80043626 == 0) {
        t = a;
        if (t >= 0) {
            t <<= 8;
            D_80062C06 = t;
            if (t != 0) {
                D_80062C06 = t | 0xFF;
            }
            func_800271E8(1, D_80062C06);
        }
    }
}
