#include "common.h"

/* Length of a 31-character field without its trailing blanks. */
s32 func_80113BA4_ovl5(u8 *arg0) {
    s32 i;

    for (i = 0x1E; i >= 0; i--) {
        if (arg0[i] != 0 && arg0[i] != ' ') {
            break;
        }
    }
    return i + 1;
}
