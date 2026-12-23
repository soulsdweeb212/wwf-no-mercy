#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_8011449C_ovl5(void) {
    func_801409D4_ovl5(1, 6, 0, 0x80, 0, 1);
    func_801409D4_ovl5(1, 7, 0, 0x80, 0, 1);
    func_801409D4_ovl5(1, 0x1C, 0xF, 5, 0, 3);
    func_801409D4_ovl5(1, 0x22, 0, 0x80, 0, 3);
    func_801409D4_ovl5(1, 0x28, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x29, 0x12, 5, 0, 0);
}
