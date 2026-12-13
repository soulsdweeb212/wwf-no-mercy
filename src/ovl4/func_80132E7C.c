#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
s32 func_8012E040();
#endif
void func_80132E24();

s32 func_80132E7C(u8 *arg0, s32 arg1, s32 arg2) {
    s16 *c = (s16 *)(arg0 + 0xB4);
    func_80132E24(arg0, arg1 & 0xFFFF);
    if (func_8012E040(0x2EE)) {
        *c = *c + 1;
    }
    if (*c <= 0) {
        if (arg2 == 0) return 1;
        *c = 0;
    }
    return 0;
}
