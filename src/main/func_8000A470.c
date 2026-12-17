#include "common.h"

void func_80003C94(s32 *, s32, void *);
extern u16 D_80045980[];
extern u8 D_80065E60[];

s32 func_80009654(s32 a0, s32 a1);

/* func_8000A470 - name: loadFontVariant(n)
 *
 * Loads the resource D_80045980[n % 10] (n below 0 counts as 0) into D_80065E60, the buffer where func_8000A4DC
 * loads the font resource 0x4477 (inferred: one of ten versions of that font).
 *
 * Worth knowing:
 *   - Called from overlays 1 and 2; func_80106AB0_ovl2 passes D_800BD5A0.
 */
void func_8000A470(s32 a0) {
    s32 sp10[4];
    if (a0 < 0) a0 = 0;
    func_80003C94(sp10, D_80045980[a0 % 10], D_80065E60);
}
