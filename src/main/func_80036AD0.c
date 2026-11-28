#include "common.h"

extern s32 func_80036B28();
extern s32 _Printf(s32 (*)(), char *, char *, void *);

s32 func_80036AD0(char *buf, char *fmt, ...) {
    char *ap = __builtin_next_arg(fmt);
    s32 r = _Printf(func_80036B28, buf, fmt, ap);
    if (r >= 0) {
        buf[r] = 0;
    }
    return r;
}

void func_80038820(s32 *m) {
    s32 one = 0x3F800000;
    m[0] = one;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0;
    m[5] = one;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0;
    m[9] = 0;
    m[10] = one;
    m[11] = 0;
    m[12] = 0;
    m[13] = 0;
    m[14] = 0;
    m[15] = one;
}
