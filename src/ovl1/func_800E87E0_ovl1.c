#include "common.h"

extern s32 D_801056D0;

s32 func_800E87E0_ovl1(s32 arg0, s32 arg1) {
    s32 ret = -1;
    s32 cur = D_801056D0;

    if (cur == arg0) {
        ret = 0;
    } else if (arg0 < cur) {
        D_801056D0 = cur - arg1;
        if (D_801056D0 < arg0) {
            D_801056D0 = arg0;
        }
    } else {
        D_801056D0 = cur + arg1;
        if (arg0 < D_801056D0) {
            D_801056D0 = arg0;
        }
    }
    return ret;
}
