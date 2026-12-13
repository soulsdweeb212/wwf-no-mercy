#include "common.h"

/* identical to func_80006E2C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
s32 func_8000093C(s32);
#endif

/* Release the two heap allocations referenced by arg0 (+0 and +4) and clear the
 * pointers. */
void func_80010120(void *arg0) {
    s32 a;
    s32 b;

    a = *(s32 *)((s8 *)arg0 + 0);
    if (a != 0) {
        func_8000093C(a);
        *(s32 *)((s8 *)arg0 + 0) = 0;
    }
    b = *(s32 *)((s8 *)arg0 + 4);
    if (b != 0) {
        func_8000093C(b);
        *(s32 *)((s8 *)arg0 + 4) = 0;
    }
}
