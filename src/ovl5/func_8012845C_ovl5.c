#include "common.h"

s32 func_80128750_ovl5(s16);

s32 func_8012845C_ovl5(s32 arg0, s16 *arg1, s32 *arg2, s32 *arg3) {
    s32 i;
    s32 n;

    for (i = 0; i < 5; i++) {
        n = func_80128750_ovl5(arg1[i]);
        if (arg0 < n) {
            *arg2 = arg1[i];
            *arg3 = arg0;
            return i;
        }
        arg0 -= n;
    }
    return 0;
}
