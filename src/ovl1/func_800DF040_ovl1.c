#include "common.h"

/* The angle of the vector (arg0, arg1), 0x1000 to a full turn; -1 for a zero vector. */
s32 func_800DF040_ovl1(s32 arg0, s32 arg1) {
    f32 x;
    f32 u;
    f32 a;
    s32 sign;
    s32 i;
    s32 r;

    if ((arg0 == 0) & (arg1 == 0)) {
        return -1;
    }
    if (arg0 == 0) {
        return arg1 > 0 ? 0 : 0x800;
    }
    if (arg1 == 0) {
        return arg0 < 0 ? 0xC00 : 0x400;
    }
    x = (f64)arg1 / (f64)arg0;
    if (x > 1.0f) {
        sign = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        sign = -1;
        x = 1.0f / x;
    } else {
        sign = 0;
    }
    u = 0.0f;
    for (i = 20; i > 0; i--) {
        u = i * i * x * x / (2 * i + 1 + u);
    }
    if (sign > 0) {
        a = 1.570795 - x / (1.0f + u);
    } else if (sign < 0) {
        a = -1.570795 - x / (1.0f + u);
    } else {
        a = x / (1.0f + u);
    }
    r = -4096.0f * a * (1.0 / 6.28318);
    if (arg0 < 0) {
        r -= 0x400;
    } else {
        r += 0x400;
    }
    return r & 0xFFF;
}
