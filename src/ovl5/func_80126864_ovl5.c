#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
s32 func_80145754_ovl5();

void func_80126864_ovl5(void) {
    func_80145754_ovl5();
    func_801409D4_ovl5(0, 0x31, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0xB, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0xC, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0xD, 0xF, 5, 0, 0);
}
