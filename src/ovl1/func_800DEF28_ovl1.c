#include "common.h"

typedef struct {
    s16 v;
    s16 t;
} Key;

extern f64 D_80103290;

f32 func_800DEF28_ovl1(s32 arg0, Key *arg1, s32 arg2, f64 *arg3) {
    s32 pad[1];
    s32 lo;
    s32 hi;
    s32 mid;
    f64 t;
    f64 h;

    lo = 0;
    hi = arg2 - 1;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if ((arg1[mid].t & 0xFFFE) < arg0) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }
    t = arg0 - (arg1[lo].t & 0xFFFE);
    h = (arg1[lo + 1].t & 0xFFFE) - (arg1[lo].t & 0xFFFE);
    return (((arg3[lo + 1] - arg3[lo]) * t / h + arg3[lo] * D_80103290) * t
            + ((f32)(arg1[lo + 1].v - arg1[lo].v) / h - (2.0 * arg3[lo] + arg3[lo + 1]) * h)) * t
           + (f32)arg1[lo].v;
}
