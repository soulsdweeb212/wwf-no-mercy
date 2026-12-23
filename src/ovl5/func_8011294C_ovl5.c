#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_80150334;
extern s32 D_801477C8;

void func_8011294C_ovl5(void) {
    s32 i;

    func_801409D4_ovl5(1, 0, 0xF, 5, 0, 0);
    func_801409D4_ovl5(1, 7, 0xF, 5, 0, 3);
    func_801409D4_ovl5(1, 5, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 6, 0, 0x80, 0, 0);
    for (i = 0; i < D_80150334; i++) {
        func_801409D4_ovl5(1, i + 0xD, 0xF, 5, 0, 0);
    }
    func_801409D4_ovl5(1, 1, 0xF, 5, 0, 1);
    func_801409D4_ovl5(1, 2, 0xF, 5, 0, 1);
    func_801409D4_ovl5(0, 4, 0, 0, 0, 0);
    func_801409D4_ovl5(0, 5, 0, 0, -0x64, 0);
    func_801409D4_ovl5(0, 6, 0, 0, -0x64, 0);
    func_801409D4_ovl5(0, 7, 0, 0, -0x64, 0);
    D_801477C8 = -1;
}
