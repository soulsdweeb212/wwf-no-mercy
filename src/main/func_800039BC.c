#include "common.h"

s32 func_8002782C(s32);
void func_800271E8(s32, s16);
void func_80027884(s32, s16);
extern s32 D_80043620;
extern s16 D_80043624;
extern s16 D_80043626;
extern s16 D_80062C04;
extern s16 D_80062C06;

s32 func_8000390C(void);

void func_80003944(s8 a);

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

