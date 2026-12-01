#include "common.h"

/* n is never set: the ROM reads an uninitialised register */
s32 func_801458B4_ovl3(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n;

    if (n >= 0) {
        if (arg0[n] == 0) {
            if (arg1 < arg2) {
                if (arg3 == 0) {
                    arg0[n] = 1;
                } else {
                    arg0[n] = 2;
                }
            } else {
                if (arg3 != 0) {
                    arg0[n] = 1;
                } else {
                    arg0[n] = 2;
                }
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
