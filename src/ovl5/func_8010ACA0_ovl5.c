#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8010ACA0_ovl5(void) {
    s32 i;

    i = 0;
    do {
        func_801409D4_ovl5(0, i + 0x17, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, i + 0x1D, 0xF, 5, 0, 0);
        i += 1;
    } while (i < 6);
    func_801409D4_ovl5(0, 0x23, 0xF, 5, 0, 3);
    func_801409D4_ovl5(0, 0x2D, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x2E, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x2B, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 0x33, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 0x2F, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 0x4C, 0x12, 5, 0, 0);
    if (func_801409D4_ovl5(0, 0x36, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
    }
}
