#include "common.h"

extern s32 D_8015031C;
extern s32 D_80150420;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_801166B0_ovl5(void) {
    s32 i;

    D_8015031C = -1;
    func_801409D4_ovl5(1, D_80150420, 0, 0x80, 0, 1);
    for (i = 0; i < 5; i++) {
        func_801409D4_ovl5(1, i + 0x12, 0, 0x80, 0, 1);
    }
    func_801409D4_ovl5(1, 0x17, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x18, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x1E, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x1F, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x20, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x21, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x22, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x23, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x24, 0, 0x80, 0, 0);
}
