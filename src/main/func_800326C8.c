#include "common.h"

/* identical to func_8001ED40 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Scales arg0 by 2^arg2 (integer power of two). */
f64 func_800326C8(f64 arg0, s32 arg2) {
    f64 ret;

    ret = arg0;
    if (arg2 != 0) {
        ret *= (f64) (1 << arg2);
    }
    return ret;
}
