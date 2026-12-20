#include "common.h"

extern u16 D_80097EEC;
extern s32 D_800A4038[];
extern s32 D_800A957C;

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
