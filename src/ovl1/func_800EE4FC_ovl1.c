#include "common.h"

typedef struct {
    u8 pad0[0xA];
    u8 unkA;
} Unk54;

extern Unk54 *D_80097F14;
extern u16 D_800F8BA0[];

/* func_800EE4FC_ovl1 - name: entrantCode(n)
 *
 * Returns the wrestler code for entrant kind n: 16 gives 0x200 | the low 4 bits of the current match's +0xA, 17 the
 * same with 10 added first; others D_800F8BA0[n].
 *
 * Worth knowing:
 *   - The current match is the row of D_800F8FA4 whose address run record +0x54 (D_80097F14) holds.
 */
u16 func_800EE4FC_ovl1(s32 arg0) {
    u16 ret;

    switch (arg0) {
        case 16:
            ret = (D_80097F14->unkA & 0xF) | 0x200;
            break;
        case 17:
            ret = ((D_80097F14->unkA + 0xA) & 0xF) | 0x200;
            break;
        default:
            ret = D_800F8BA0[arg0];
            break;
    }
    return ret;
}
