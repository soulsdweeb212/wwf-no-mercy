#include "common.h"

#ifdef TARGET_PC
/* PC: D_80097EEC is the first of the four wrestler ids at +0x2C of the run record D_80097EC0 (port_decls.h,
 * RunRecord), the only variable there. */
extern RunRecord D_80097EC0;
#define D_80097EEC D_80097EC0.unk2C[0]
#else
extern u16 D_80097EEC;
#endif
extern s32 D_800A4038[];
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif

/* func_800ED860_ovl1 - name: mapResultForTeam(result)
 *
 * Turns a match result for the run's first wrestler (run record +0x2C): with rule flag 4 (D_800A957C), 1 when his
 * slot 0, 1 or 2 matches result's low two bits (1, 2, 3), else 2; with rule flag 8 and the wrestler in slot 2, swaps
 * 1 and 2; otherwise returns result unchanged.
 *
 * Worth knowing:
 *   - That 1 is a win and 2 a loss is inferred.
 */
s32 func_800ED860_ovl1(s32 arg0) {
    if (D_800A957C & 4) {
        u16 id = D_80097EEC;

        if ((D_800A4038[0] == id && (arg0 & 3) == 1) || (D_800A4038[1] == id && (arg0 & 3) == 2)
            || (D_800A4038[2] == id && (arg0 & 3) == 3)) {
            return 1;
        }
        return 2;
    }
    if (D_800A957C & 8) {
        if (D_800A4038[2] == D_80097EEC) {
            if (arg0 == 1) {
                return 2;
            }
            if (arg0 == 2) {
                return 1;
            }
        }
    }
    return arg0;
}
