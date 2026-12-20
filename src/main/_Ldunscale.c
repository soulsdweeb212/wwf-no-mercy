#include "common.h"

/* Originally func_8003F59C (its address name in decompdecomp's split assembly); the name _Ldunscale comes from decompdecomp's symbol list. */

/* _Ldunscale - name: _Ldunscale(pex, px)
 *
 * libultra's split of a double for printf: px points to the double, read as four 16-bit words, the most significant
 * first. For a finite number other than 0 it sets the exponent to 0x3FF (so the value lies in [1, 2)), stores the
 * old exponent less 0x3FE in *pex and returns -1. It returns 1 for an infinity and 2 for a NaN (*pex 0 for both),
 * and 0 with *pex 0 for zero and the denormals.
 *
 * Terms:
 *   exponent   bits 4 to 14 of the first word (0x7FF0): 0x7FF for infinities and NaNs.
 *
 * Worth knowing:
 *   - Called by _Ldtob before it turns the value into digits.
 *   - A branch returns 2 for a negative exponent field, which cannot happen (the field is 0 to 0x7FF).
 */
short _Ldunscale(short *pex, void *px) {
    unsigned short *ps = (unsigned short *)px;
    short xchar = (ps[0] & 0x7FF0) >> 4;

    if (xchar == 0x7FF) {
        *pex = 0;
        return (ps[0] & 0xF) || ps[1] || ps[2] || ps[3] ? 2 : 1;
    } else if (xchar > 0) {
        ps[0] = (ps[0] & ~0x7FF0) | 0x3FF0;
        *pex = xchar - 0x3FE;
        return -1;
    } else if (xchar < 0) {
        return 2;
    } else {
        *pex = 0;
        return 0;
    }
}
