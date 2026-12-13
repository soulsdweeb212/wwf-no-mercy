#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares them, with the types of their definitions */
s32 func_8000AE78();
s32 func_8000B560(s32);
#endif

#ifdef TARGET_PC
/* PC: the N64 function takes no parameter and returns nothing. Its caller's a0 reaches func_8000AE78 unchanged, and
 * func_8000B560's result stays in v0, where the callers read it: in the asm no instruction before the first jal writes
 * a0, and none after the second writes v0. The PC takes the caller's first argument and returns that result. */
u8 *func_8000B5E8(s32 a) {
    return (u8 *)func_8000B560(func_8000AE78(a));
}
#else
void func_8000B5E8(void) {
    func_8000B560(func_8000AE78());
}
#endif
