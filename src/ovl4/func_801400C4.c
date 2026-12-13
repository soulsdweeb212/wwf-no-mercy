#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 and func_800063BC */
s32 func_80003C94(void *, s32, void *);
s32 func_800063BC(void *, ...);
#endif
extern u8 D_8009FE70[];

void func_8013CAE4(s32 arg0, u16 arg1);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801382BC */
s32 func_801382BC();
#endif
s32 func_8013F5D4(u8 *arg0);

typedef struct { s32 a[45]; } T180;
extern T180 D_8016AE10[];
void bzero(void *, s32);
void func_801400C4(s32 arg0) {
    T180 *p = &D_8016AE10[arg0];
    s32 *q = p->a;
    bzero(p, 0xB4);
    q[0] = -1; q[1] = -1; q[2] = -1; q[3] = -1; q[4] = -1; q[5] = -1; q[6] = -1;
}
