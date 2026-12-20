#include "common.h"

void func_80018220(s16);
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif
extern u8 D_80125808[];

/* func_8010AD20_ovl2 - name: playEntrySound(n)
 *
 * Moves n by the kind of match (unless the rule flags D_800A957C have flag 1: + 2 with flag 2, else + 6) and, when n
 * is 0 or more, passes D_80125808[n] to func_80018220 unless it is 0xB3.
 *
 * Worth knowing:
 *   - In this game func_80018220 does nothing (it returns -1); that the numbers were sounds and 0xB3 means none is
 *     inferred (playChosenSounds, func_8010AD7C_ovl2, uses 0xB3 for none too).
 */
void func_8010AD20_ovl2(s32 arg0) {
    if (!(D_800A957C & 1)) {
        if (D_800A957C & 2) {
            arg0 += 2;
        } else {
            arg0 += 6;
        }
    }
    if (arg0 >= 0) {
        u8 v = D_80125808[arg0];

        if (v != 0xB3) {
            func_80018220(v);
        }
    }
}
