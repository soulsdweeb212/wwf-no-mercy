#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_80119624_ovl5(void) {
    func_801409D4_ovl5(1, 0, 0xF, 5, 0, 3);
}
