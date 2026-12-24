#include "common.h"

typedef struct Game {
    char pad0[0x104];
    s32 unk104;
    char pad108[0xC];
    s16 unk114;
} Game;

extern Game D_800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3();
#endif
s32 func_8010BDF0_ovl3(s32);

/* func_8010B1C8_ovl3 - name: slotSide(slot)
 *
 * The side of match slot slot: in game mode 0xE 5 for slots 5 and up, else 0; in a team match the even slot of its
 * pair; with bit 16 of the rule flags and five or more slots (D_800A9478 + 0x114), the low byte of
 * func_8010BDF0_ovl3(slot); otherwise slot itself.
 *
 * Terms:
 *   game mode    func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags   the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 */
s32 func_8010B1C8_ovl3(s32 arg0) {
    if (func_801091F0_ovl3() == 0xE) {
        return arg0 >= 5 ? 5 : 0;
    }
    if (D_800A9478.unk104 & 2) {
        return arg0 & ~1;
    }
    if (D_800A9478.unk104 & 0x10000) {
        if (D_800A9478.unk114 < 5) {
            return arg0;
        }
        return func_8010BDF0_ovl3(arg0) & 0xFF;
    }
    return arg0;
}
