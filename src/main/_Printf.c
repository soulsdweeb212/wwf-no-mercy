#include "common.h"

/* Originally func_8003D810 (its address name in decompdecomp's split assembly); the name _Printf comes from decompdecomp's symbol list. */

typedef struct Pft {
    union { long long ll; double ld; } v;
    char *s;
    s32 n0, nz0, n1, nz1, n2, nz2, prec, width;
    u32 nchar;
    u32 flags;
    char qual;
} Pft;
extern char D_80056480[], D_800564A0[], D_80054B40[], D_80054B64[];
extern s32 D_80056488[];
char *strchr(const char *, s32);
#ifdef TARGET_PC
/* PC: _Putfld takes the arguments' va_list (the compiler's __builtin_va_list, which <stdarg.h> calls va_list); the
 * N64 walks a char * through them in memory. */
void _Putfld(Pft *, __builtin_va_list *, char, char *);
#else
void _Putfld(Pft *, char **, char, char *);
#endif

#define ISDIGIT(c) ((u8)((c) - '0') < 10)
#define ATOI(dst, src) \
    for (dst = 0; ISDIGIT(*src); src++) { if (dst < 999) dst = dst * 10 + *src - '0'; }
#define PUT(str, n) \
    if ((n) > 0) { \
        if ((arg = (*pfn)(arg, str, n)) != 0) x.nchar += (n); \
        else return x.nchar; \
    }
#define PAD(str, n) \
    if ((n) > 0) { \
        s32 i, j = (n); \
        for (; j > 0; j -= i) { \
            i = 32 < (u32)j ? 32 : j; \
            PUT(str, i); \
        } \
    }

/* _Printf - name: _Printf(pfn, arg, fmt, ap)
 *
 * libultra's core of printf: walks the format text fmt, hands each run of plain characters to the output function pfn,
 * and for each % conversion reads its flags, width, precision and size letter (one of D_800564A0; ll counts as L),
 * formats the next argument from ap (_Putfld) and writes it with its padding. Returns the number of characters written.
 *
 * Terms:
 *   pfn   the output function: pfn(arg, text, count) takes count characters and returns the new arg, or NULL to stop.
 *         sprintf's is func_80036B28, which copies into a buffer.
 *   ap    where the arguments lie on the stack, after the format (the N64's va_list).
 *
 * Worth knowing:
 *   - When pfn returns NULL, _Printf stops and returns the count so far.
 */
#ifdef TARGET_PC
/* PC: ap is the address of the caller's va_list (__builtin_va_list). On the N64 the arguments lie in memory, 4-byte
 * aligned (8 for a 64-bit one), and ap walks through them. */
s32 _Printf(char *(*pfn)(char *, const char *, s32), char *arg, const char *fmt, __builtin_va_list *ap) {
    Pft x;
    char ac[32];

    x.nchar = 0;
    for (;;) {
        const char *s;
        char c;
        const char *t;

        s = fmt;
        for (c = *s; c != 0 && c != '%';) c = *++s;
        PUT(fmt, s - fmt);
        if (c == 0) return x.nchar;
        s++;
        x.flags = 0;
        for (; (t = strchr(D_80056480, *s)) != 0; s++)
            x.flags |= D_80056488[t - D_80056480];
        if (*s == '*') {
            /* the next argument, an s32 (the N64 aligns ap to 4 bytes and reads it there) */
            x.width = __builtin_va_arg(*ap, s32);
            if (x.width < 0) {
                x.width = -x.width;
                x.flags |= 4;
            }
            s++;
        } else {
            ATOI(x.width, s);
        }
        if (*s != '.') {
            x.prec = -1;
        } else if (*++s == '*') {
            /* the next argument, an s32, as above */
            x.prec = __builtin_va_arg(*ap, s32);
            s++;
        } else {
            ATOI(x.prec, s);
        }
        x.qual = strchr(D_800564A0, *s) ? *s++ : 0;
        if (x.qual == 'l' && *s == 'l') {
            x.qual = 'L';
            s++;
        }
        /* ap is already the va_list's address (the N64 passes the address of its own ap) */
        _Putfld(&x, ap, *s, ac);
        x.width -= x.n0 + x.nz0 + x.n1 + x.nz1 + x.n2 + x.nz2;
        if (!(x.flags & 4)) PAD(D_80054B40, x.width);
        PUT(ac, x.n0);
        PAD(D_80054B64, x.nz0);
        PUT(x.s, x.n1);
        PAD(D_80054B64, x.nz1);
        PUT(x.s + x.n1, x.n2);
        PAD(D_80054B64, x.nz2);
        if (x.flags & 4) PAD(D_80054B40, x.width);
        fmt = s + 1;
    }
}
#else
s32 _Printf(char *(*pfn)(char *, const char *, s32), char *arg, const char *fmt, char *ap) {
    Pft x;
    char ac[32];

    x.nchar = 0;
    for (;;) {
        const char *s;
        char c;
        const char *t;

        s = fmt;
        for (c = *s; c != 0 && c != '%';) c = *++s;
        PUT(fmt, s - fmt);
        if (c == 0) return x.nchar;
        s++;
        x.flags = 0;
        for (; (t = strchr(D_80056480, *s)) != 0; s++)
            x.flags |= D_80056488[t - D_80056480];
        if (*s == '*') {
            s32 *q = (s32 *)(((s32)ap + 3) & ~3);
            ap = (char *)(q + 1);
            x.width = *q;
            if (x.width < 0) {
                x.width = -x.width;
                x.flags |= 4;
            }
            s++;
        } else {
            ATOI(x.width, s);
        }
        if (*s != '.') {
            x.prec = -1;
        } else if (*++s == '*') {
            s32 *q = (s32 *)(((s32)ap + 3) & ~3);
            ap = (char *)(q + 1);
            x.prec = *q;
            s++;
        } else {
            ATOI(x.prec, s);
        }
        x.qual = strchr(D_800564A0, *s) ? *s++ : 0;
        if (x.qual == 'l' && *s == 'l') {
            x.qual = 'L';
            s++;
        }
        _Putfld(&x, &ap, *s, ac);
        x.width -= x.n0 + x.nz0 + x.n1 + x.nz1 + x.n2 + x.nz2;
        if (!(x.flags & 4)) PAD(D_80054B40, x.width);
        PUT(ac, x.n0);
        PAD(D_80054B64, x.nz0);
        PUT(x.s, x.n1);
        PAD(D_80054B64, x.nz1);
        PUT(x.s + x.n1, x.n2);
        PAD(D_80054B64, x.nz2);
        if (x.flags & 4) PAD(D_80054B40, x.width);
        fmt = s + 1;
    }
}
#endif
