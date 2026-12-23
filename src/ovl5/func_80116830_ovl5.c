#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_8013EC90_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);

/* Shows (arg0 != 0) or hides the question about a change of gender. */
void func_80116830_ovl5(u8 arg0) {
    if (arg0) {
        func_8013EC90_ovl5(0, 0x3F, 160, 120, 200, 100, -1, -1, 1);
        func_801409D4_ovl5(0, 0x3F, 0xA, -5000, 0, 0);
        func_8013AB54_ovl5(0, 0x40, 160, 90, 10, 10, "Would you like to", 5, -1, -1);
        func_8013AB54_ovl5(0, 0x41, 160, 100, 10, 10, "change superstar gender?", 5, 0x40, -1);
        func_8013AB54_ovl5(0, 0x42, 160, 110, 10, 10, "You will have to re-select any", 5, -1, -1);
        func_8013AB54_ovl5(0, 0x43, 160, 120, 10, 10, "options previously made if you", 5, -1, -1);
        func_8013AB54_ovl5(0, 0x44, 160, 130, 10, 10, "decide to change the gender.", 5, -1, -1);
        func_801409D4_ovl5(0, 0x46, 2, 120, 152, 0);
        func_801409D4_ovl5(0, 0x48, 2, 120, 152, 0);
        func_801409D4_ovl5(0, 0x40, 0xA, -10000, 0, 0);
        func_801409D4_ovl5(0, 0x41, 0xA, -10000, 0, 0);
        func_801409D4_ovl5(0, 0x42, 0xA, -10000, 0, 0);
        func_801409D4_ovl5(0, 0x43, 0xA, -10000, 0, 0);
        func_801409D4_ovl5(0, 0x44, 0xA, -10000, 0, 0);
        func_801409D4_ovl5(0, 0x3F, 0x10, 3, 0, 1);
        func_801409D4_ovl5(0, 0x40, 0x10, 3, 0, 1);
        func_801409D4_ovl5(0, 0x41, 0x10, 3, 0, 1);
        func_801409D4_ovl5(0, 0x42, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x43, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x44, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x46, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x47, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x49, 0x10, 3, 0, 0);
    } else {
        func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 1);
        func_801409D4_ovl5(0, 0x40, 0xF, 5, 0, 1);
        func_801409D4_ovl5(0, 0x41, 0xF, 5, 0, 1);
        func_801409D4_ovl5(0, 0x42, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x43, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x44, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
    }
}
