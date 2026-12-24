#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010B254_ovl3 */
void func_8010B254_ovl3(s32, s32, s32);
#endif
extern s32 D_800A4038[];
extern s32 D_800A8958[];

/* func_8010B468_ovl3 - name: placeEntrantWrestler(slot, index, flags, level)
 *
 * func_8010B254_ovl3 for entrant index: D_800A4038[index] with D_800A8958[index] ORed with flags.
 *
 * Worth knowing:
 *   - The C declares three parameters; its caller's a3 reaches func_8010B254_ovl3 unchanged as level, as in
 *     func_8010B428_ovl3.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes three parameters and calls func_8010B254_ovl3 with three: its caller's a3 (level)
 * reaches it unchanged as the fourth (no instruction writes a3 before the jal). The PC takes level and passes it on
 * (port_decls.h). */
void func_8010B468_ovl3(s32 slot, s32 index, s32 flags, s32 level) {
    s32 wrestler = D_800A4038[index];
    s32 costumeFlags = D_800A8958[index] | flags;
    func_8010B254_ovl3(slot, wrestler, costumeFlags, level);
}
#else
void func_8010B468_ovl3(s32 arg0, s32 i, s32 flags) {
    func_8010B254_ovl3(arg0, D_800A4038[i], D_800A8958[i] | flags);
}
#endif
