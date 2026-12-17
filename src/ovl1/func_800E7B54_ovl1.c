#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E75E0_ovl1 */
s32 func_800E75E0_ovl1(s32, s32);
#endif
extern u16 D_800F6850[];
extern u16 D_800F6EE4[];
extern u16 *D_8010665C;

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
