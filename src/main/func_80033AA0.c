#include "common.h"

/* identical to func_800201C0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_80033C20();
extern s32 D_80053740;

/* Register the object-node heap arg0 on first use. */
void func_80033AA0(s32 arg0) {
    if (D_80053740 == 0) {
        D_80053740 = arg0;
        func_80033C20();
    }
}
