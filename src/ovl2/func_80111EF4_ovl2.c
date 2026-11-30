#include "common.h"

/* Writes the letter arg0 moved on by arg2 places (kept inside its own case); returns -1 at the end of the text. */
s32 func_80111EF4_ovl2(u8 arg0, u8 *arg1, s32 arg2) {
    s32 n;
    s32 ok;

    if (arg2 != 0 && ((arg0 >= 'A' && arg0 <= 'Z') || (arg0 >= 'a' && arg0 <= 'z'))) {
        n = arg0 + arg2;
        if (arg0 > 'Z') {
            ok = n <= 'z';
        } else {
            ok = n <= 'Z';
        }
        if (!ok) {
            n -= 0x19;
        }
        *arg1 = n;
        return 0;
    }
    if (arg0 == 0) {
        *arg1 = ' ';
        return -1;
    }
    *arg1 = arg0;
    return 0;
}
