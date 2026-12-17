#include "common.h"

s32 func_800E75E0_ovl1(s32, s32);
extern u16 D_800F6850[];
extern u16 D_800F6EE4[];
extern u16 *D_8010665C;

/* func_800E7B54_ovl1 - name: fillMoveTable(ids, table)
 *
 * For each id of the list ids (up to a 0), sets table[D_800F6850[id]] to the entry of D_800F6EE4 for that id's move
 * (moveInfo, func_800E75E0_ovl1, of D_8010665C[id]'s low 12 bits).
 *
 * Worth knowing:
 *   - The N64 C steps arg0 and reads *arg0 in one statement, which C leaves unordered. The ROM's code reads the id
 *     at arg0 before the call (for moveInfo) and again at the same place after it (for the place in table), and
 *     only then steps arg0.
 */
void func_800E7B54_ovl1(u8 *arg0, u16 *arg1) {
    do {
        arg1[D_800F6850[*arg0++]] = D_800F6EE4[func_800E75E0_ovl1(*arg0, D_8010665C[*arg0] & 0xFFF)];
    } while (*arg0 != 0);
}
