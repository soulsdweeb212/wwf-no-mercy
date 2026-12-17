#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E75E0_ovl1 */
s32 func_800E75E0_ovl1(s32, s32);
#endif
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
#ifdef TARGET_PC
/* PC: the N64 text steps ids and reads *ids again in one statement, which C leaves unordered; the asm reads the id
 * at ids before the call and again at the same place after it, and only then steps ids. The PC keeps that id in a
 * local and steps ids after the call. */
void func_800E7B54_ovl1(u8 *ids, u16 *table) {
    u8 id;
    u16 info;

    do {
        id = *ids;
        info = func_800E75E0_ovl1(id, D_8010665C[id] & 0xFFF);
        table[D_800F6850[id]] = D_800F6EE4[info];
        ids++;
    } while (*ids != 0);
}
#else
void func_800E7B54_ovl1(u8 *arg0, u16 *arg1) {
    do {
        arg1[D_800F6850[*arg0++]] = D_800F6EE4[func_800E75E0_ovl1(*arg0, D_8010665C[*arg0] & 0xFFF)];
    } while (*arg0 != 0);
}
#endif
