#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
s32 func_800173C0(s16);
#endif
s32 func_800278E4(s32, u32);

void func_80108548_ovl5(s16 arg0, u32 arg1) {
    s32 owner;

    owner = func_800173C0(arg0);
    if (arg1 >= 0x101U) {
        arg1 = 0x80;
    }
    func_800278E4(owner, arg1);
}
