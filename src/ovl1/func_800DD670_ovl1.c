#include "common.h"

s32 func_800DD740_ovl1(s32);
s32 func_800E0E04_ovl1(s32 *, s32, s32);

/* Append an entry described by (func_800DD740_ovl1(arg1), arg2) to the display list in
 * *arg0, updating *arg0 and returning the helper's result. */
s32 func_800DD670_ovl1(s32 *arg0, s32 arg1, s32 arg2) {
    s32 cur;
    s32 ret;

    cur = *arg0;
    ret = func_800E0E04_ovl1(&cur, func_800DD740_ovl1(arg1), arg2);
    *arg0 = cur;
    return ret;
}
