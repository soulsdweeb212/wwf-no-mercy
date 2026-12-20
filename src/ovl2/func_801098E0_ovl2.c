#include "common.h"

extern s32 D_800A957C;

/* func_801098E0_ovl2 - name: pointForRules(n)
 *
 * Returns n moved by the kind of match in the rule flags D_800A957C: n + 8 with flag 2, n with flag 1, otherwise
 * n + 4 (inferred: each kind of match has its own set of numbers).
 */
s32 func_801098E0_ovl2(s32 arg0) {
    if (D_800A957C & 2) {
        return arg0 + 8;
    }
    if (D_800A957C & 1) {
        return arg0;
    }
    return arg0 + 4;
}
