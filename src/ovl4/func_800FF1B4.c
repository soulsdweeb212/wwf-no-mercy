#include "common.h"

typedef struct { char pad[0x64]; s32 f64; } S800FF;
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(void *, void *);
#endif
extern char D_8014D1A8[];
extern s32 D_8014D1D8[];
extern char D_80159674[];
extern S800FF *D_8015A6F0;

s32 func_800FF1B4(void) {
    s32 i;
    s32 k;
    char *p;
    for (i = 0; i < 4; i++) {
        if (func_8012E0DC(func_8012E294(D_8014D1D8[i], D_8015A6F0->f64)) < 0xAA) {
            return i * 2;
        }
    }
    i = 0;
    k = 1;
    p = D_8014D1A8;
    do {
        if (func_8012E0DC(func_8012E294(func_8012EA9C(D_80159674, p), D_8015A6F0->f64)) < 0xAA) {
            return k;
        }
        k += 2;
        i++;
        p += 0xC;
    } while (i < 4);
    return -1;
}
