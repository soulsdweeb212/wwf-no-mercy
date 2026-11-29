#include "common.h"

extern s32 func_8000FE4C(void *, s32, s32, s32, s32);
extern s16 D_80158F12;
extern char D_80158F18[];
extern u32 *D_80158F2C;

s32 func_800E57F8(u8 a, u8 b, u8 c, u8 d) {
    u32 *p;
    u32 v;
    if (d < D_80158F12) {
        D_80158F12 = D_80158F12 - d;
        func_8000FE4C(D_80158F18, a, b, c, (u8)D_80158F12);
        return 1;
    }
    p = D_80158F2C;
    v = *p;
    D_80158F12 = 0;
    *p = v | 0x80;
    return 0;
}
