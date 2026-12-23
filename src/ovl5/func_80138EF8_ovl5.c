#include "common.h"

s32 func_800030F4();
s32 func_80138E10_ovl5();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80138FE8_ovl5 and func_801409D4_ovl5 */
s32 func_80138FE8_ovl5(s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_80147BF0;
extern s8 D_8016CBB4;

s32 func_80138EF8_ovl5(void) {
    s32 count;

    count = D_80147BF0 + 1;
    D_80147BF0 = count;
    if (count == D_8016CBB4) {
        func_800030F4();
        func_801409D4_ovl5(0, 0, 0, 0x80, 0, 9);
        func_801409D4_ovl5(0, 0, 0x2A, 0, 0, 9);
        D_80147BF0 = D_8016CBB4 - 2;
        return 0;
    }
    if (func_80138E10_ovl5() & 0xFF) {
        return 0;
    }
    D_80147BF0 = 0;
    func_801409D4_ovl5(0, 0, 0x29, 0, 0, 9);
    func_80138FE8_ovl5(1);
    return 1;
}
