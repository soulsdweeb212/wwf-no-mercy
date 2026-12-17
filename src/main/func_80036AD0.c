#include "common.h"

#ifdef TARGET_PC
/* PC: the types of the definitions of func_80036B28 and _Printf, which takes the address of a va_list (the
 * compiler's __builtin_va_list, which <stdarg.h> calls va_list). */
char *func_80036B28(char *dst, const char *src, s32 n);
s32 _Printf(char *(*pfn)(char *, const char *, s32), char *arg, const char *fmt, __builtin_va_list *ap);
#else
extern s32 func_80036B28();
extern s32 _Printf(s32 (*)(), char *, char *, void *);
#endif

/* func_80036AD0 - name: sprintf(buf, fmt, ...)
 *
 * libultra's sprintf: formats into buf through _Printf and ends it with a zero.
 */
#ifdef TARGET_PC
/* PC: the arguments after fmt are a va_list. On the N64 they lie in memory after fmt, where __builtin_next_arg points,
 * and _Printf walks them. */
s32 func_80036AD0(char *buf, char *fmt, ...) {
    __builtin_va_list ap;
    s32 r;

    __builtin_va_start(ap, fmt);
    r = _Printf(func_80036B28, buf, fmt, &ap);
    __builtin_va_end(ap);
    if (r >= 0) {
        buf[r] = 0;
    }
    return r;
}
#else
s32 func_80036AD0(char *buf, char *fmt, ...) {
    char *ap = __builtin_next_arg(fmt);
    s32 r = _Printf(func_80036B28, buf, fmt, ap);
    if (r >= 0) {
        buf[r] = 0;
    }
    return r;
}

#endif
