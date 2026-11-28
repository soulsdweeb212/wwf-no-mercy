#include "common.h"

/* identical to func_8001EC60 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern const f64 D_800561A8;   /* 2^N upper bound */
extern const f64 D_800561B0;   /* 2^-N scaling */
extern const f64 D_800561B8;   /* 0.5 */

/* frexp-style split: normalise |x| into [0.5, 1) by repeated halving/doubling,
 * returning the mantissa and storing the exponent in *exp. Zero returns itself
 * with exponent 0. */
f64 func_800325E8(f64 x, s32 *exp) {
    f64 v;
    f64 r;

    *exp = 0;
    if (x == 0.0)
        return x;
    v = x;
    if (!(x > 0.0))
        v = -x;
    while (D_800561A8 <= v) {
        v *= D_800561B0;
        (*exp)++;
    }
    while (v < D_800561B8) {
        v *= 2.0;
        (*exp)--;
    }
    r = v;
    if (!(x > 0.0))
        r = -r;
    return r;
}
