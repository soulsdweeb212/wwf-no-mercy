#include "common.h"

s32 func_800007D4(s32);
s32 func_800E18E4_ovl1(s32 *);
s32 func_80108574_ovl3();
s32 func_8010A458_ovl3();
s32 func_8011C5B0_ovl3();
extern s32 D_800457A0;
extern s32 D_800F5CF0;
extern s32 D_80155624;
extern s32 D_80155628;
extern s32 D_8015562C;
extern s32 D_80155634;
extern s32 D_80155638;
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
    D_8015562C = func_800007D4(0x12000);
    D_80155638 = func_800007D4(0xA000);
    D_80155624 = func_800007D4(0x11000);
    D_80155628 = func_800007D4(0x6F00);
    func_80108574_ovl3();
    func_8010A458_ovl3();
    func_8011C5B0_ovl3();
}
