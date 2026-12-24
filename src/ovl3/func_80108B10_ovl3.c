#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
s32 func_800007D4(s32);
#endif
s32 func_800E18E4_ovl1(s32 *);
s32 func_80108574_ovl3();
s32 func_8010A458_ovl3();
s32 func_8011C5B0_ovl3();
extern s32 D_800457A0;
extern s32 D_800F5CF0;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80155624 (entries), D_80155628 (draw nodes) and D_8015562C */
extern s32 D_80155624;
extern s32 D_80155628;
extern s32 D_8015562C;
#endif
extern s32 D_80155634;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80155638 */
extern s32 D_80155638;
#endif
extern f32 D_80155640;

/* func_80108B10_ovl3 - name: menusStart()
 *
 * Starts the menus (overlay 3's first entry calls it): func_800E18E4_ovl1(&D_800F5CF0), clears D_800457A0 and
 * D_80155634 (which of the two display lists and vertex blocks this frame fills: 0 or 1), sets the scale D_80155640 to
 * 1, allocates the menus' memory (two display lists at
 * D_8015562C, 0x12000 bytes; the frames' vertices at D_80155638, 0xA000; the entry records at D_80155624, 0x11000;
 * the draw nodes at D_80155628, 0x6F00), builds the scene (func_80108574_ovl3), picks the first screen
 * (func_8010A458_ovl3) and calls func_8011C5B0_ovl3.
 *
 * Terms:
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - func_80108BB0_ovl3 (the second entry's) frees the four blocks.
 *   - 0x11000 bytes hold 0x200 entry records, 0x6F00 bytes 0x60 draw nodes.
 */
void func_80108B10_ovl3(void) {
    func_800E18E4_ovl1(&D_800F5CF0);
    D_800457A0 = 0;
    D_80155634 = 0;
    D_80155640 = 1.0f;
#ifdef TARGET_PC
    /* PC: the two display lists are counted in commands, 16 bytes each here (port_decls.h, MENU_DL_COMMANDS). */
    D_8015562C = func_800007D4(2 * MENU_DL_COMMANDS * sizeof(Gfx));
#else
    D_8015562C = func_800007D4(0x12000);
#endif
    D_80155638 = func_800007D4(0xA000);
#ifdef TARGET_PC
    /* PC: the blocks hold as many entries and draw nodes as on the N64, in their PC sizes (port_decls.h's MenuEntry
     * and MenuDrawNode). */
    D_80155624 = func_800007D4(MENU_ENTRY_COUNT * sizeof(MenuEntry));
    D_80155628 = func_800007D4(MENU_DRAW_NODE_COUNT * sizeof(MenuDrawNode));
#else
    D_80155624 = func_800007D4(0x11000);
    D_80155628 = func_800007D4(0x6F00);
#endif
    func_80108574_ovl3();
    func_8010A458_ovl3();
    func_8011C5B0_ovl3();
}
