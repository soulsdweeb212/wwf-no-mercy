#include "common.h"

extern s32 D_8008D2A4;

s32 func_800293DC(s32 arg0) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a2;

    var_a2 = 0;
    do {
        temp_a1 = D_8008D2A4 * 2;
        temp_v0 = D_8008D2A4 & 0x48000000;
        temp_v1 = (temp_v0 == 0x48000000) | (temp_v0 == 0x08000000);
        D_8008D2A4 = temp_a1;
        var_a2 += 1;
        if (temp_v1 != 0) {
            D_8008D2A4 = temp_a1 | 1;
        }
    } while (var_a2 < 8);
    return (s32) ((f32) arg0 * (((f32) D_8008D2A4 / 65536.0f) / 65536.0f));
}
