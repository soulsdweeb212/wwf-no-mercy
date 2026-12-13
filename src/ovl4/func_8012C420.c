#include "common.h"

typedef struct { char pad[0xA4]; s16 fA4; char pad2[0x2F9-0xA6]; u8 f2F9; } S0;
typedef struct { char pad[0x9E]; s16 f9E; } S1;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C474 */
void func_8012C474(void *, void *, f32, u16, s32, s32);
#endif
void func_8012C420(S0 *a0, S1 *a1, f32 a2, u16 a3) {
    s32 v;
    if (a0->fA4 <= a0->f2F9) { v = a1->f9E; } else { v = -1; a1 = NULL; }
    func_8012C474(a0, a1, a2, a3, v, 1);
}
