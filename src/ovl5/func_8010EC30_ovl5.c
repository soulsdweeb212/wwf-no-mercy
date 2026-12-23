#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8010EC30_ovl5(void) {
    s32 i;

    for (i = 0; i < 0xD; i++) {
        if (func_801409D4_ovl5(1, i, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, i, 0xF, 5, 0, 1);
        }
    }
    func_801409D4_ovl5(1, 0x39, 0xF, 5, 0, 0);
}
