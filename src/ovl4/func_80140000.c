#include "common.h"

typedef struct { u8 p0[6]; s16 h6; u8 p8[2]; s16 hA; u8 pC[0x38]; f32 a, b, c; s32 d, e, f, g; u8 pad[0x54]; } P;
extern P D_8016AE10[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80024F84 */
s32 func_80024F84(s16, s16, s16, f32 *);
#endif
void func_80140000(s32 i) {
    f32 t[7];
    P *p = &D_8016AE10[i];
    t[0] = p->a; t[1] = p->b; t[2] = p->c;
    ((s32 *)t)[3] = p->d; ((s32 *)t)[4] = p->e; ((s32 *)t)[5] = p->f; ((s32 *)t)[6] = p->g;
    func_80024F84(i, p->hA, p->h6, t);
    p->a = t[0]; p->b = t[1]; p->c = t[2];
    p->d = ((s32 *)t)[3]; p->e = ((s32 *)t)[4]; p->f = ((s32 *)t)[5]; p->g = ((s32 *)t)[6];
}
