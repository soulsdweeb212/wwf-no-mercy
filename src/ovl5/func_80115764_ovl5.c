#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
s32 func_80145754_ovl5();

void func_80115764_ovl5(void) {
    func_801409D4_ovl5(1, 8, 0, 0x80, 0, 1);
    func_801409D4_ovl5(1, 9, 0, 0x80, 0, 1);
    func_80145754_ovl5();
}
