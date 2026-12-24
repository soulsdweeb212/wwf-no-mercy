#include "common.h"

typedef struct Game {
    char pad0[0x104];
    s32 unk104;
} Game;

extern Game D_800A9478;

#ifdef TARGET_PC
/* PC: the N64 function is void. In a team match it leaves func_8011298C_ovl3's result in v0, otherwise
 * func_8010AC98_ovl3's, which it calls with no argument: its own a0 (index) reaches it unchanged (no instruction on
 * that path writes a0). Its callers read v0 as the text's address. The PC passes index on and returns the address
 * (port_decls.h declares func_8010AC98_ovl3 and func_8010ACD4_ovl3, which return their texts, and
 * func_8011298C_ovl3). */
u8 *func_8010AD64_ovl3(s32 index) {
    if (D_800A9478.unk104 & 2) {
        u8 *firstText = func_8010ACD4_ovl3(index * 2);
        u8 *secondText = func_8010ACD4_ovl3((index * 2) | 1);
        u8 *joinedText = func_8011298C_ovl3(firstText, secondText);
        return joinedText;
    }
    u8 *text = func_8010AC98_ovl3(index);
    return text;
}
#else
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
#endif
