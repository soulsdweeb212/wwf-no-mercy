#include "common.h"

typedef struct S {
    f32 x;
    f32 pad4;
    f32 z;
    f32 v[3];
    s32 unk18;
} S;
extern f64 D_801510D0;
f32 sqrtf(f32);
s32 func_8012E294(s32, s32);
void func_8012E374(s32, f32 *, s32, f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(f32 *, s32, f32 *);
#endif

#ifdef TARGET_PC
/* PC: the N64 function names one parameter, but the second argument that its callers pass, the address of a vector, is
 * still in a1 at the call of func_8012ECA0, which reads it there (no instruction before that jal writes a1; the N64
 * code below stands for it with the unset u). The PC takes it and passes it on. */
f32 func_8012E434(S *s, void *pos) {
#else
f32 func_8012E434(S *s) {
#endif
    f32 a[3];
    f32 b[3];
    f32 t, xx, zz, q;
#ifndef TARGET_PC
    s32 u;
#endif
    if (s->x == 0.0) s->x = 0.1f;
    if (s->z == 0.0) s->z = 0.1f;
#ifdef TARGET_PC
    func_8012ECA0(s->v, pos, a);
#else
    func_8012ECA0(s->v, u, a);
#endif
    func_8012E374(0, a, func_8012E294(0, s->unk18), b);
    if (b[0] == 0.0) return s->z;
    if (b[2] == 0.0) return s->x;
    t = b[2] / b[0];
    xx = s->x * s->x;
    zz = s->z * s->z;
    q = zz / (zz / xx + t * t);
    return sqrtf(q + (f32)((D_801510D0 - q / xx) * zz));
}
