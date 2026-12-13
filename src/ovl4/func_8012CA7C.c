#include "common.h"

typedef struct {
    s16 id;
    s16 b;
    s16 c;
    s16 pad;
    f32 f;
    s32 x;
    s32 y;
} Ent8012CA7C;
extern Ent8012CA7C D_8014D70C[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012C9B0 */
s32 func_8012C928(s32 *, s32, s32, s32);
s32 func_8012C9B0(s32 *, s32, s32, f32, s32, s32);
#endif

u16 func_8012CA7C(s32 *a0, s32 *a1, s32 *a2, u16 a3)
{
    s32 i;
    for (i = 0; D_8014D70C[i].id != -1; i++) {
        if (D_8014D70C[i].id == a0[5]) {
            if (a2) {
                a2 = (s32 *)((s32)a2 & -(D_8014D70C[i].c == a2[5]));
            }
            a1 = (s32 *)((s32)a1 & -(D_8014D70C[i].b == a1[5]));
            if (a1 == 0 && a2 == 0) {
                return func_8012C928(a0, D_8014D70C[i].y, a3, D_8014D70C[i].x);
            }
            return func_8012C9B0(a0, (s32)a1, (s32)a2, D_8014D70C[i].f, a3, D_8014D70C[i].x);
        }
    }
    return 0;
}
