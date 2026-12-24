#include "common.h"

typedef struct { u8 pad0[0x104]; s32 flags; } S800A9478;
extern S800A9478 D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif

/* func_8010D3B0_ovl3 - name: matchTitleText()
 *
 * A text id for the kind of match by the game mode and the rule flags: 0x721, 0x725 or 0x72C in game mode 4, 0x719 in
 * mode 1, otherwise 0x711, 0x704, 0x70B or 0x700 (inferred: the match's title).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 */
s32 func_8010D3B0_ovl3(void) {
    s32 flags = D_800A9478.flags;
    s32 id;

    switch (func_801091F0_ovl3()) {
    case 4:
        if (flags & 1) {
            id = 0x721;
        } else if (flags & 4) {
            id = 0x725;
        } else {
            id = 0x72C;
        }
        break;
    case 1:
        id = 0x719;
        break;
    default:
        if (flags & 2) {
            id = 0x711;
        } else if (flags & 4) {
            id = 0x704;
        } else if (flags & 8) {
            id = 0x70B;
        } else {
            id = 0x700;
        }
        break;
    }
    return id;
}
