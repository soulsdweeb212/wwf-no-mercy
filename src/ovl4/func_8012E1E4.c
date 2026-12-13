#include "common.h"

s32 func_8012E1CC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C();
#endif

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters and returns nothing. Its caller's a0 and a1 reach func_8012EA9C unchanged,
 * as its two arguments (no instruction before that jal writes them), and func_8012E1CC, its last call, leaves its
 * result in v0, where the callers read it. The PC takes the two addresses, passes them on and returns that result. */
s32 func_8012E1E4(void *a, void *b) {
    return func_8012E1CC(func_8012EA9C(a, b));
}
#else
void func_8012E1E4(void) {
    func_8012E1CC(func_8012EA9C());
}
#endif
