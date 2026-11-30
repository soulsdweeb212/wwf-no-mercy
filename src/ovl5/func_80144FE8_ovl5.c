#include "common.h"

s32 func_8003D7C0(u8 *);

/* The number of characters of a string that are not a space or a tab. */
s32 func_80144FE8_ovl5(u8 *s) {
    s32 len = func_8003D7C0(s);
    s32 n = 0;
    u8 c;

    while ((c = *s) != 0) {
        s++;
        n += c == ' ' || c == '\t';
    }
    return len - n;
}
