#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C474 */
s32 func_8012C474(void *, s32, f32, s32, s32, s32);
#endif
typedef struct { u8 p0[0x8A]; u16 f8A; u8 p1[0xA4-0x8C]; s16 fA4; u8 p2[0x2EF-0xA6]; u8 f2EF; u8 f2F0; u8 f2F1; } S;

void func_8012C0D8(S *a) {
    f32 f;
    s32 lim = a->fA4;
    u8 t;
    if (a->f2F1 >= lim) {
        f = 2.0f;
    } else {
        t = a->f2EF;
        f = 4.0f;
        if ((u8)(t - 0x14) < 0x1C) {
            a->f8A |= 0x6000;
        } else if (t == 2) {
            a->f8A |= 0x6000;
        }
    }
    func_8012C474(a, 0, f, 0, -1, 1);
}
