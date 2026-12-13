#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C474 */
s32 func_8012C474(void *, s32, f32, s32, s32, s32);
#endif

void func_8012C044(void *a0, s32 a1, f32 a2);

void func_8012C070(void *a0, u16 a1, f32 a2);

#ifdef TARGET_PC
/* PC: the N64 function returns nothing, but func_8012C474, its last call, leaves its result in v0, and callers read it
 * there: in the asm only the epilogue follows that jal. The PC returns it. */
s32 func_8012C00C(void *a0, f32 a1) {
    return func_8012C474(a0, 0, a1, 0, -1, 1);
}
#else
void func_8012C00C(void *a0, f32 a1) {
    func_8012C474(a0, 0, a1, 0, -1, 1);
}
#endif

