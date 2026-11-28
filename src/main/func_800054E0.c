#include "common.h"

f32 func_800054E0(f32 x) {
    f32 a, r, d;
    s32 inv = 0;
    s32 i;
    if (x > 1.0) {
        inv = 1;
        x = 1.0f / x;
    }
    if (x < -1.0) {
        inv = -1;
        x = 1.0f / x;
    }
    a = 8.0f;
    r = 0.0f;
    i = 8;
    do {
        d = a * a * x * x;
        r = d / (2.0f * a + 1.0f + r);
        a = a - 1.0;
        i--;
    } while (i > 0);
    r = x / (r + 1.0f);
    if (inv > 0) {
        return 1.5707963267948966 - r;
    }
    if (inv < 0) {
        return -1.5707963267948966 - r;
    }
    return r;
}
