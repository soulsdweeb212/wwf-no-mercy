#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 and func_800DD5A4_ovl1 */
void func_800173C0(s16);
void func_800DD5A4_ovl1(u8 *, s32, s32, s32, s32);
#endif
void func_80108910_ovl2(void);
void func_801089E8_ovl2(s32);
void func_80108FB0_ovl2(s32, s32, s32, s32);
extern s32 D_8009ED18;
extern s32 D_80133B94;
extern s32 D_80133B9C;
extern u8 D_80133BC0[];
extern u8 D_80133BD1[];
extern s32 D_8015CD60[];

/* func_80109DA8_ovl2 - name: showWinnerText()
 *
 * One frame of a result screen (inferred): aims the camera (func_801089E8_ovl2), shows the slot's wrestler
 * (func_80108FB0_ovl2), and from frame 0x80 the text D_80133BD1 (else, from frame 0x10, D_80133BC0) in the middle of
 * the screen, playing sound 0x49 or 0x48 once when it changes (func_800173C0).
 */
void func_80109DA8_ovl2(void) {
    func_80108910_ovl2();
    func_801089E8_ovl2(0);
    func_80108FB0_ovl2(0, D_80133B94, 0x31D4, D_8015CD60[D_80133B94] | 0x40);
    if (D_80133BD1[0] != 0 && D_8009ED18 >= 0x80) {
        if (D_80133B9C != 0) {
            func_800173C0(0x49);
            D_80133B9C = 0;
        }
#ifdef TARGET_PC
        /* PC: the text's address goes to func_800DD5A4_ovl1 as its key (MenuKey, port_decls.h). */
        MenuKey text = menu_key_text(D_80133BD1);
        func_800DD5A4_ovl1(text, 0xF0, 0xB4, 0x8030, 0x800);
#else
        func_800DD5A4_ovl1(D_80133BD1, 0xF0, 0xB4, 0x8030, 0x800);
#endif
    } else if (D_8009ED18 >= 0x10) {
        if (D_80133B9C == 0) {
            func_800173C0(0x48);
            D_80133B9C = 1;
        }
#ifdef TARGET_PC
        /* PC: the text's address as its key, as above. */
        MenuKey text = menu_key_text(D_80133BC0);
        func_800DD5A4_ovl1(text, 0xF0, 0xB4, 0x8030, 0x800);
#else
        func_800DD5A4_ovl1(D_80133BC0, 0xF0, 0xB4, 0x8030, 0x800);
#endif
    }
}
