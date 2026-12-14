/* func_800D9960: overlay 4's entry: runs the match, and runs it again while the pause menu's "start again" has set
 * D_80151EF0. Overlay 4 is not loaded again for that, so func_800D9990 sets its own variables back itself. Suggested name:
 * matchMain(). */
#include "common.h"

s32 func_800D9990();
extern s32 D_80151EF0;

void func_800D9960(void) {
    do {
        D_80151EF0 = 0;
        func_800D9990();
    } while (D_80151EF0 != 0);
}
