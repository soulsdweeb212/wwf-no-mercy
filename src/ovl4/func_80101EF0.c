#include "common.h"

typedef struct { u8 p0[0x82]; u16 f82; u8 p84[0x1A]; s16 f9E; s16 fA0; u8 pA2[0x358-0xA2]; } E;
typedef struct { u8 p0[0x82]; u16 f82; u8 p84[0x1A]; s16 f9E; } W;
extern E *D_8016B8EC;
extern W *D_8016B8E8;
extern W *D_80159618;
extern u8 D_80159674[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1CC and func_8012EA9C */
extern void *func_8012EA9C(void *, void *);
extern s8 func_8012E1CC(void *);
#endif
void func_80101EF0(s32 *out) {
    s32 n = 0;
    s32 i = 0;
    E *e;
    out[0] = -1;
    out[1] = -1;
    e = D_8016B8EC;
    for (; i < 4; i++, e++) {
        if (e->fA0 == -1) continue;
        if (e->f9E == D_8016B8E8->f9E) continue;
        if (e->f9E == D_80159618->f9E) continue;
        if (!(D_8016B8E8->f82 & e->f82 & 0x7FF)) continue;
        out[n] = func_8012E1CC(func_8012EA9C(D_80159674, (u8 *)e + 0x120));
        n++;
        if (n >= 2) break;
    }
}
