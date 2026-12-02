#include "common.h"

s32 func_8003D7C0(s8 *arg0) {
    s8 *p;

    p = arg0;
    if (*arg0 != 0) {
        do {
            p += 1;
        } while (*p != 0);
    }
    return p - arg0;
}
