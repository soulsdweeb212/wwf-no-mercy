#include "common.h"

typedef struct { u16 a[10]; u16 b[10]; u16 c; u16 d; u16 pad[3]; u16 e; u16 f; u16 g; } S38;
extern S38 D_80159518[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
s32 func_8012E040();
#endif
void func_80132E24();

void func_80132A48(s32 i) {
    S38 *p = &D_80159518[i];
    s32 k;
    for (k = 8; k >= 0; k--) {
        p->a[k + 1] = p->a[k];
        p->b[k + 1] = p->b[k];
    }
    p->a[0] = p->c;
    p->b[0] = p->d;
    p->g = p->a[1];
    p->e = p->a[0] | p->a[1];
    p->f = p->b[0] | p->b[1];
}


