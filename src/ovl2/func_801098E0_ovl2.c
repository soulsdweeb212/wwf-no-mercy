#include "common.h"

#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif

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
