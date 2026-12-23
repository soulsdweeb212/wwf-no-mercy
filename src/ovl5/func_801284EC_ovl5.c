#include "common.h"

s32 func_801286E0_ovl5(s16 *);
s32 func_80128750_ovl5(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 */
u8 func_800D9AB0_ovl1(s32, s16, s16);
#endif

s32 func_801284EC_ovl5(s16 *arg0, s16 *arg1) {
    s32 total;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s16 *p;
    s16 *q;

    total = func_801286E0_ovl5(arg1);
    for (i = 0; i < total; i++) {
        arg0[i] = i;
    }
    for (; i < 300; i++) {
        arg0[i] = -1;
    }
    n = 0;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < func_80128750_ovl5(arg1[i]); j++) {
            if (func_800D9AB0_ovl1(6, arg1[i], j) == 0) {
                (arg0 + j)[n] = -1;
            }
        }
        n += func_80128750_ovl5(arg1[i]);
    }
    p = arg0;
    q = p;
    k = 0;
    for (i = 0; i < 300; i++, p++) {
        if (*p != -1) {
            *q = *p;
            k++;
            q++;
        }
    }
    return k;
}
