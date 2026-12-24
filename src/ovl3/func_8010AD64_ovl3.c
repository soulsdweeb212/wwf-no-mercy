#include "common.h"

typedef struct Game {
    char pad0[0x104];
    s32 unk104;
} Game;

extern Game D_800A9478;

void func_8010AC98_ovl3();
s32 func_8010ACD4_ovl3(s32);
u8 *func_8011298C_ovl3(u8 *, u8 *);

/* func_8010AD64_ovl3 - name: slotText(index)
 *
 * The text of side index: in a team match (bit 1 of the rule flags) the texts of slots 2 index and 2 index + 1
 * (func_8010ACD4_ovl3) joined by func_8011298C_ovl3, otherwise slot index's (func_8010AC98_ovl3). Overlay 1's
 * func_800EA474_ovl1 draws it for sides 0 and 1.
 *
 * Terms:
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *
 * Worth knowing:
 *   - Defined void; its callers read the last call's result in v0. It calls func_8010AC98_ovl3 with no argument: its
 *     argument is index, still in a0.
 */
void func_8010AD64_ovl3(s32 arg0) {
    if (D_800A9478.unk104 & 2) {
        func_8011298C_ovl3(func_8010ACD4_ovl3(arg0 * 2), func_8010ACD4_ovl3((arg0 * 2) | 1));
        return;
    }
    func_8010AC98_ovl3();
}
