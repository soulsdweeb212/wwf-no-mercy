#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
void func_800DD634_ovl1(s32, s32, s32, s32, s32);
void func_800E4F80_ovl1(s32);
void func_800E511C_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E514C_ovl1 (it returns the address of a name) */
s32 func_800E514C_ovl1(s32);
#endif
s32 func_800E518C_ovl1(s32);
s32 func_800E51C8_ovl1(void);
void func_800E522C_ovl1(s32);
s32 func_800E88AC_ovl1(s32, s32);
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_80104BF8;

/* func_800E9788_ovl1 - name: askDeletePakFile()
 *
 * Shows file D_800A93C4's name and size and the question 0xF5C5; on yes deletes it (func_800E522C_ovl1, inferred),
 * reads the list again (func_800E511C_ovl1, func_800E4F80_ovl1) and moves the cursor to 0, or -1 when no file is
 * left; on yes or no goes to state 0x52.
 */
void func_800E9788_ovl1(void) {
#ifdef TARGET_PC
    /* PC: the name's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
    func_800DD5A4_ovl1(menu_key_text(func_800E514C_ovl1(D_800A93C4)), 0x60, 0x38, 0x30, 1);
#else
    func_800DD5A4_ovl1(func_800E514C_ovl1(D_800A93C4), 0x60, 0x38, 0x30, 1);
#endif
    func_800DD634_ovl1(func_800E518C_ovl1(D_800A93C4) / 256 + (D_800A93C4 << 24), 0x17C, 0x38, 0x30, 0x101);
    func_800DD5A4_ovl1(0xF5C5, 0xF0, 0x64, 0x30, 0xC00);
    switch (func_800E88AC_ovl1(0xF5C2, 6)) {
        case 1:
            func_800E522C_ovl1(D_800A93C4);
            func_800E511C_ovl1();
            func_800E4F80_ovl1(D_80104BF8);
            if (func_800E51C8_ovl1() != 0) {
                D_800A93C4 = 0;
            } else {
                D_800A93C4 = -1;
            }
        case -1:
            D_800A872C = 0x52;
            break;
    }
}
