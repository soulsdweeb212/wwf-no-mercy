#include "common.h"

s32 __osGetId(s32 *);

s32 func_8003B1D0(s32 *arg0) {
    s32 ret;
    if (*arg0 & 5) {
        ret = __osGetId(arg0);
        if (ret == 0) {
            *arg0 &= ~4;
        }
    } else {
        ret = 5;
    }
    return ret;
}
