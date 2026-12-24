#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 and func_800DD614_ovl1 */
s32 func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
s32 func_800DD614_ovl1(s32, s32, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010AD64_ovl3 */
s32 func_8010AD64_ovl3(s32);
#endif

/* func_800EA474_ovl1 - name: drawTwoSideTexts()
 *
 * Draws the texts 0xF664 and 0xF665 and under each the text of a side, func_8010AD64_ovl3(0) and (1)
 * (func_800DD614_ovl1).
 *
 * Worth knowing:
 *   - func_8010AD64_ovl3 is defined void on the N64: the texts' addresses are what its last call left in v0
 *     (func_8000A830's or func_8011298C_ovl3's; inferred: the wrestlers' or teams' names).
 */
void func_800EA474_ovl1(void) {
    func_800DD5A4_ovl1(0xF664, 0xF0, 0x50, 0x8030, 0xC22);
#ifdef TARGET_PC
    /* PC: func_8010AD64_ovl3 returns the address of a text (port_decls.h), which the key holds whole (MenuKey). */
    u8 *firstText = func_8010AD64_ovl3(0);
    func_800DD614_ovl1(menu_key_text(firstText), 0xF0, 0x78, 0x8030, 0xC22);
#else
    func_800DD614_ovl1(func_8010AD64_ovl3(0), 0xF0, 0x78, 0x8030, 0xC22);
#endif
    func_800DD5A4_ovl1(0xF665, 0xF0, 0x96, 0x8030, 0xC22);
#ifdef TARGET_PC /* PC: a text's address, as above */
    u8 *secondText = func_8010AD64_ovl3(1);
    func_800DD614_ovl1(menu_key_text(secondText), 0xF0, 0xB4, 0x8030, 0xC22);
#else
    func_800DD614_ovl1(func_8010AD64_ovl3(1), 0xF0, 0xB4, 0x8030, 0xC22);
#endif
}
