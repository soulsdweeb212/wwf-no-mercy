#include "common.h"

/* identical to cosf in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* func_80034EF0: single-precision cosine. For exponents below 310 it reduces x to a
 * small argument around a multiple n of pi/2 (constants D_80056318..D_80056340),
 * evaluates the minimax polynomial (D_800562F8..D_80056310) and flips the sign
 * for odd n. Larger-magnitude inputs lose precision through the reduction, so
 * it returns D_80056470 for NaN and D_80056330 otherwise. */
extern f64 D_800562F8;
extern f64 D_80056300;
extern f64 D_80056308;
extern f64 D_80056310;
extern f64 D_80056318;
extern f64 D_80056320;
extern f64 D_80056328;
extern f64 D_80056338;
extern f64 D_80056340;
extern f32 D_80056330;
extern f32 D_80056470;

f32 func_80034EF0(f32 x) {
    double dx;
    double xsq;
    double poly;
    double dn;
    float xabs;
    int n;
    double result;
    int ix;
    int xpt;

    ix = *(int *)&x;
    xpt = (ix >> 22) & 0x1FF;

    if (xpt < 310) {
        xabs = (0 < x) ? x : -x;
        dx = xabs;

        dn = dx * D_80056318 + D_80056338;
        if (0 <= dn)
            n = dn + D_80056338;
        else
            n = dn - D_80056338;
        dn = n;

        dn -= D_80056340;
        dx -= dn * D_80056320;
        dx -= dn * D_80056328;

        xsq = dx * dx;

        poly = (((D_80056310 * xsq) + D_80056308) * xsq + D_80056300) * xsq + D_800562F8;

        result = dx + ((dx * xsq) * poly);

        if ((n & 0x1) == 0)
            return result;
        else
            return -(float)result;
    }

    if (x != x)
        return D_80056470;
    return D_80056330;
}
