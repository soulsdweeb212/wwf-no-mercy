#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800055D8 */
f32 func_800055D8();
#endif
s32 func_8012E178(f32);

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters and returns nothing. Its caller's f12 and f14 reach func_800055D8
 * unchanged, as its two arguments (no instruction before that jal writes them), and func_8012E178, its last call,
 * leaves its result in v0, where the callers read it. The PC takes the two floats, passes them on and returns that
 * result. */
s32 func_8012ED34(f32 x, f32 y) {
    return func_8012E178(func_800055D8(x, y));
#else
void func_8012ED34(void) {
    func_8012E178(func_800055D8());
#endif
}
