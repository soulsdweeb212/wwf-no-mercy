#include "common.h"

extern s32 D_8008D2A4;

s32 func_800293DC(s32 arg0) {
    s32 shifted;
    s32 bits;
    s32 feedback;
    s32 i;

    i = 0;
    do {
        shifted = D_8008D2A4 * 2;
        bits = D_8008D2A4 & 0x48000000;
        feedback = (bits == 0x48000000) | (bits == 0x08000000);
        D_8008D2A4 = shifted;
        i += 1;
        if (feedback != 0) {
            D_8008D2A4 = shifted | 1;
        }
    } while (i < 8);
    return (s32) ((f32) arg0 * (((f32) D_8008D2A4 / 65536.0f) / 65536.0f));
}
