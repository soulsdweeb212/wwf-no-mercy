#include "common.h"

s32 func_8000FE4C(s32 *, s32, s32, s32, s32);
extern s16 D_80158F12;
extern u8 D_80158F13;
extern s32 D_80158F18;
extern s32 *D_80158F2C;

s32 func_800E5750(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_v0;

    if (D_80158F12 < 0xFF) {
        temp_v0 = D_80158F12 + (arg3 & 0xFF);
        D_80158F12 = temp_v0;
        if (temp_v0 >= 0x100) {
            D_80158F12 = 0xFF;
        }
        func_8000FE4C(&D_80158F18, arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, (s32) D_80158F13);
        *D_80158F2C &= ~0x80;
        return 1;
    }
    return 0;
}
