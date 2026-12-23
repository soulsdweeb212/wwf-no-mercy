#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8010CD78_ovl5(u8 arg0) {
    if (arg0 != 0) {
        func_801409D4_ovl5(0, 4, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 5, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 6, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 7, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0x64, 0);
    } else {
        func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
        func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
        func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
        func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
        func_801409D4_ovl5(0, 0, 0xF, 5, 0, 0);
    }
}
