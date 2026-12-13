#include "common.h"

s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif

s32 func_8012E208(s32 *angle, s32 target, s32 step) {
    s32 diff = func_8012E294(target, *angle);

    if (func_8012E0DC(diff) < step) {
        *angle = target;
        return 1;
    }
    if (diff < 0) {
        diff = -step;
    } else {
        diff = step;
    }
    *angle = func_8012E13C(*angle, diff);
    return 0;
}
