#include "common.h"

typedef struct { s32 a; s32 b; s32 c; } T3;
s32 func_800EC880(void *, s32);
s32 func_800EC8EC(void *, void *);
s32 func_800ED6E8(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
s32 func_80112074(void *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
s32 func_8011D05C(s8);
#endif
s32 func_80130180(void *);
extern f64 D_80151A40;

void func_80139E74(u8 *arg0);

s32 func_80138E30(T3 *p, s32 n) {
    if (++p->c >= n) {
        p->c = 0;
        if (++p->b >= 0x3C) {
            p->b = 0;
            p->a++;
        }
        return 1;
    }
    return 0;
}
