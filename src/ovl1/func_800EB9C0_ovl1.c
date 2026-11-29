#include "common.h"

s32 func_80036110(void);

void func_800EB9C0_ovl1(s32 *arg0, s32 arg1) {
    s32 pad[1];
    s32 i;
    s32 a;
    s32 b;
    s32 t;

    for (i = 0; i < arg1; i++) {
        a = func_80036110() % arg1;
        b = func_80036110() % arg1;
        t = arg0[a];
        arg0[a] = arg0[b];
        arg0[b] = t;
    }
}
