#include "common.h"

/* identical to func_80017554 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
s32 func_8002DEE0();
extern s32 D_80053410;
extern s32 D_80053414;

/* Shut down the registered root object and clear the shared state pool pointers. */
void func_8002DC74(void) {
    if (D_80053410 != 0) {
        func_8002DEE0();
        D_80053410 = 0;
        D_80053414 = 0;
    }
}
