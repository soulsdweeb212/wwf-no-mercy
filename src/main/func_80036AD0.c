#include "common.h"

extern s32 func_80036B28();
extern s32 _Printf(s32 (*)(), char *, char *, void *);

/* func_80036AD0 - name: sprintf(buf, fmt, ...)
 *
 * libultra's sprintf: formats into buf through _Printf and ends it with a zero.
 */
s32 func_80036AD0(char *buf, char *fmt, ...) {
    char *ap = __builtin_next_arg(fmt);
    s32 r = _Printf(func_80036B28, buf, fmt, ap);
    if (r >= 0) {
        buf[r] = 0;
    }
    return r;
}

