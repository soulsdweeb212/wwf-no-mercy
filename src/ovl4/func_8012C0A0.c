#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C474 */
s32 func_8012C474(void *, s32, f32, s32, s32, s32);
#endif

void func_8012C044(void *a0, s32 a1, f32 a2);

void func_8012C070(void *a0, u16 a1, f32 a2);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
void func_8012C00C(void *a0, f32 a1);
#endif

void func_8012C0A0(void *a0, f32 a1) {
    func_8012C474(a0, 0, a1, 0, -1, 2);
}
