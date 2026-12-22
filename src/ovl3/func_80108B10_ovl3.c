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
#ifdef TARGET_PC
/* PC: these hold the addresses of heap blocks. port_decls.h declares D_8015562C (the display lists); the menu entries
 * at D_80155624 and the nodes at D_80155628 have no PC type yet (each file that reads them has a view of its own). */
extern void *D_80155624;
extern void *D_80155628;
#else
extern s32 D_80155624;
extern s32 D_80155628;
extern s32 D_8015562C;
#endif
extern s32 D_80155634;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80155638 */
extern s32 D_80155638;
#endif
extern f32 D_80155640;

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
    D_80155624 = func_800007D4(0x11000);
    D_80155628 = func_800007D4(0x6F00);
    func_80108574_ovl3();
    func_8010A458_ovl3();
    func_8011C5B0_ovl3();
}
