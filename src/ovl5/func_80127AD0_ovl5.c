#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_80127AD0_ovl5(s32 arg0, u8 arg1) {
    s32 i;

    if (arg1) {
        for (i = 0; i < 5; i++) {
            if (func_801409D4_ovl5(1, arg0 + i, 0x16, 0, 0, 0) != 0) {
                func_801409D4_ovl5(1, arg0 + i, 0xF, 5, 0, 0);
            }
        }
        if (func_801409D4_ovl5(1, 8, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, 8, 0, 0x80, 0, 0);
        }
    } else {
        for (i = 0; i < 5; i++) {
            func_801409D4_ovl5(1, arg0 + i, 0, 0x80, 0, 0);
        }
        func_801409D4_ovl5(1, 8, 0, 0x80, 0, 0);
    }
}
