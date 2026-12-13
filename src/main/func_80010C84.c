#include "common.h"

typedef struct S_80010C84 { u8 pad0[2]; s8 n; u8 pad3[0x11]; s16 *p; } S;
extern s32 D_80047EB8;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80069EF0 */
extern s16 *D_80069EF0[4];
#endif
extern s16 *D_80069F00[4];

#ifdef TARGET_PC
/* PC: port_decls.h declares the record void *, because each file reads it through a view of its own. */
_Static_assert(offsetof(S, p) == offsetof(ModelPart, vtx), "S's layout");

void func_80010C84(s16 arg0, void *part, f32 arg2) {
    S *arg1 = part;
#else
void func_80010C84(s16 arg0, S *arg1, f32 arg2) {
#endif
    s16 *dst, *a, *b;
    u32 i, j;
    s32 pad[2];
    if (D_80047EB8 == 0) {
        dst = arg1->p;
        a = D_80069EF0[arg0];
        b = D_80069F00[arg0];
        for (i = 0; i < arg1->n; i++) {
            for (j = 0; j < 3; j++) {
                s16 t = a[j];
                dst[j] = t + (b[j] - t) * arg2;
            }
            dst += 8; a += 8; b += 8;
        }
    }
}
