#include "common.h"

/* identical to func_8001EFE4 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Scales arg0 by base^exponent, where the base is the 16.16 value
 * (arg2<<16 | arg3&0xFFFF) and the exponent is arg1>>3 (binary exponentiation). */
f32 func_8003296C(f32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 a;
    f32 r;
    s32 samples;
    s32 i;

    samples = arg1 >> 3;
    if (samples == 0) {
        return arg0;
    }
    a = 1.0f;
    r = ((f32) (arg2 << 0x10) + (f32) (arg3 & 0xFFFF)) / 65536.0f;
    for (i = 0; i < 0x20; i++) {
        if (samples & 1) {
            a *= r;
        }
        samples = samples >> 1;
        if (samples == 0) {
            break;
        }
        r *= r;
    }
    return arg0 * a;
}
