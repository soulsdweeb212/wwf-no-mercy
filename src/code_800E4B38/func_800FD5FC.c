#include "common.h"

extern f64 D_8014FC10;
extern f64 D_8014FC18;

f32 func_800FD5FC(s32 arg0, f32 *arg1) {
    f32 r;
    switch (arg0) {
    case 0:
        r = D_8014FC10 - arg1[2];
        break;
    case 1:
        r = D_8014FC10 - arg1[0];
        break;
    case 2:
        r = arg1[2] + D_8014FC18;
        break;
    case 3:
        r = arg1[0] + D_8014FC18;
        break;
    default:
        r = 230.0f;
        break;
    }
    return r;
}
