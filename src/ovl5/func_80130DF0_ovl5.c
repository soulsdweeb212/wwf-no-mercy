#include "common.h"

u8 *func_80130DF0_ovl5(s32 n, u8 *buf) {
    u8 *digits = "0123456789,";
    u8 *end = buf;
    u8 *p;
    u8 c;
    s32 r;

    do {
        r = n % 10;
        n /= 10;
        c = r;
        do {
            for (p = end; p > buf; p--) {
                p[0] = p[-1];
            }
            end++;
            buf[0] = digits[c];
            c = 10;
        } while ((end - buf) % 4 == 3 && n > 0);
    } while (n > 0);
    *end = 0;
    return buf;
}
