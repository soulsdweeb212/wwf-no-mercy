#include "common.h"

/* identical to func_80017510 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_8002E270(s32);
extern s32 D_80053410;
extern s32 D_80053414;

/* Register the root object arg0 and initialize the shared state pools only once. */
void func_8002DC30(s32 arg0, s32 arg1) {
    if (D_80053410 == 0) {
        D_80053410 = arg0;
        if (D_80053414 == 0) {
            D_80053414 = arg0;
            func_8002E270(arg1);
        }
    }
}
