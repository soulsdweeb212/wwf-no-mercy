#include "common.h"

u8 *func_8003D7E4(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 n;
    u8 *src;
    u8 *dst;
    u8 c;

    src = arg1;
    n = arg2;
    dst = arg0;
    if (n != 0) {
        do {
            c = *src;
            src += 1;
            n -= 1;
            *dst = c;
            dst += 1;
        } while (n != 0);
    }
    return arg0;
}
