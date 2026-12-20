#include "common.h"

/* Originally func_8003DD90 (its address name in decompdecomp's split assembly); the name _Putfld comes from decompdecomp's symbol list. */

typedef struct Pft {
    s64 v;
    char *s;
    s32 n0, nz0, n1, nz1, n2, nz2;
    s32 prec;
    s32 width;
    s32 nchar;
    u32 flags;
    s8 qual;
} Pft;
void _Litob(Pft *, s32);
void _Ldtob(Pft *, s32);
s32 func_8003D7C0(char *);

#ifdef TARGET_PC
/* PC: the next argument, of type T, from the caller's va_list (__builtin_va_list). The N64 aligns its char * to a bytes
 * and reads a T there. */
#define AL(ap, T, a) __builtin_va_arg(*(ap), T)
#else
#define AL(ap, T, a) (*(T *)((*(ap) = (char *)(((u32)*(ap) + (a - 1)) & ~(a - 1)) + sizeof(T)) - sizeof(T)))
#endif

/* _Putfld - name: _Putfld(x, ap, code, buf)
 *
 * libultra's formatting of one printf conversion: by code (c, d, i, o, u, x, X, e, E, f, g, G, n, p, s, %) it takes
 * the next argument from *ap, moves *ap past it, and writes the converted text into the record x (whole numbers
 * through _Litob, floats through _Ldtob); _Printf then writes it out.
 *
 * Worth knowing:
 *   - ap is passed by address so that the argument pointer moves on for _Printf too.
 *   - %n stores the count of characters written so far at the address the argument gives.
 */
#ifdef TARGET_PC
/* PC: ap is the address of the caller's va_list (__builtin_va_list). */
void _Putfld(Pft *x, __builtin_va_list *ap, char code, char *buf) {
    x->n0 = x->nz0 = x->n1 = x->nz1 = x->n2 = x->nz2 = 0;
    switch (code) {
    case 'c':
        buf[x->n0++] = AL(ap, s32, 4);
        break;
    case 'd':
    case 'i':
        if (x->qual == 'l') {
            x->v = AL(ap, s32, 4);
        } else if (x->qual == 'L') {
            x->v = AL(ap, s64, 8);
        } else {
            x->v = AL(ap, s32, 4);
        }
        if (x->qual == 'h') {
            x->v = (s16)x->v;
        }
        if (x->v < 0) {
            buf[x->n0++] = '-';
        } else if (x->flags & 2) {
            buf[x->n0++] = '+';
        } else if (x->flags & 1) {
            buf[x->n0++] = ' ';
        }
        x->s = buf + x->n0;
        _Litob(x, code);
        break;
    case 'o':
    case 'u':
    case 'x':
    case 'X':
        if (x->qual == 'l') {
            x->v = AL(ap, s32, 4);
        } else if (x->qual == 'L') {
            x->v = AL(ap, s64, 8);
        } else {
            x->v = AL(ap, s32, 4);
        }
        if (x->qual == 'h') {
            x->v = (u16)x->v;
        } else if (x->qual == 0) {
            x->v = (u32)x->v;
        }
        if (x->flags & 8) {
            buf[x->n0++] = '0';
            if (code == 'x' || code == 'X') {
                buf[x->n0++] = code;
            }
        }
        x->s = buf + x->n0;
        _Litob(x, code);
        break;
    case 'e':
    case 'E':
    case 'f':
    case 'g':
    case 'G':
        *(f64 *)x = AL(ap, f64, 8);
        /* The N64 tests the top bit of the double's first 16 bits in memory, its sign; x->v holds the same 64 bits, and
         * on the PC their top bit is the sign of x->v (the first 16 bits in the PC's memory are the lowest). */
        if (x->v < 0) {
            buf[x->n0++] = '-';
        } else if (x->flags & 2) {
            buf[x->n0++] = '+';
        } else if (x->flags & 1) {
            buf[x->n0++] = ' ';
        }
        x->s = buf + x->n0;
        _Ldtob(x, code);
        break;
    case 'n':
        if (x->qual == 'h') {
            *AL(ap, s16 *, 4) = x->nchar;
        } else if (x->qual == 'l') {
            *AL(ap, s32 *, 4) = x->nchar;
        } else if (x->qual == 'L') {
            *AL(ap, s64 *, 4) = (u32)x->nchar;
        } else {
            *AL(ap, s32 *, 4) = x->nchar;
        }
        break;
    case 'p':
        /* a pointer has 64 bits on the PC; all of them are printed */
        x->v = (uptr)AL(ap, void *, 4);
        x->s = buf + x->n0;
        _Litob(x, 'x');
        break;
    case 's':
        x->s = AL(ap, char *, 4);
        x->n1 = func_8003D7C0(x->s);
        if (x->prec >= 0 && x->prec < x->n1) {
            x->n1 = x->prec;
        }
        break;
    case '%':
        buf[x->n0++] = '%';
        break;
    default:
        buf[x->n0++] = code;
        break;
    }
}
#else
void _Putfld(Pft *x, char **ap, char code, char *buf) {
    x->n0 = x->nz0 = x->n1 = x->nz1 = x->n2 = x->nz2 = 0;
    switch (code) {
    case 'c':
        buf[x->n0++] = AL(ap, s32, 4);
        break;
    case 'd':
    case 'i':
        if (x->qual == 'l') {
            x->v = AL(ap, s32, 4);
        } else if (x->qual == 'L') {
            x->v = AL(ap, s64, 8);
        } else {
            x->v = AL(ap, s32, 4);
        }
        if (x->qual == 'h') {
            x->v = (s16)x->v;
        }
        if (x->v < 0) {
            buf[x->n0++] = '-';
        } else if (x->flags & 2) {
            buf[x->n0++] = '+';
        } else if (x->flags & 1) {
            buf[x->n0++] = ' ';
        }
        x->s = buf + x->n0;
        _Litob(x, code);
        break;
    case 'o':
    case 'u':
    case 'x':
    case 'X':
        if (x->qual == 'l') {
            x->v = AL(ap, s32, 4);
        } else if (x->qual == 'L') {
            x->v = AL(ap, s64, 8);
        } else {
            x->v = AL(ap, s32, 4);
        }
        if (x->qual == 'h') {
            x->v = (u16)x->v;
        } else if (x->qual == 0) {
            x->v = (u32)x->v;
        }
        if (x->flags & 8) {
            buf[x->n0++] = '0';
            if (code == 'x' || code == 'X') {
                buf[x->n0++] = code;
            }
        }
        x->s = buf + x->n0;
        _Litob(x, code);
        break;
    case 'e':
    case 'E':
    case 'f':
    case 'g':
    case 'G':
        *(f64 *)x = AL(ap, f64, 8);
        if (*(u16 *)x & 0x8000) {
            buf[x->n0++] = '-';
        } else if (x->flags & 2) {
            buf[x->n0++] = '+';
        } else if (x->flags & 1) {
            buf[x->n0++] = ' ';
        }
        x->s = buf + x->n0;
        _Ldtob(x, code);
        break;
    case 'n':
        if (x->qual == 'h') {
            *AL(ap, s16 *, 4) = x->nchar;
        } else if (x->qual == 'l') {
            *AL(ap, s32 *, 4) = x->nchar;
        } else if (x->qual == 'L') {
            *AL(ap, s64 *, 4) = (u32)x->nchar;
        } else {
            *AL(ap, s32 *, 4) = x->nchar;
        }
        break;
    case 'p':
        x->v = (s32)AL(ap, void *, 4);
        x->s = buf + x->n0;
        _Litob(x, 'x');
        break;
    case 's':
        x->s = AL(ap, char *, 4);
        x->n1 = func_8003D7C0(x->s);
        if (x->prec >= 0 && x->prec < x->n1) {
            x->n1 = x->prec;
        }
        break;
    case '%':
        buf[x->n0++] = '%';
        break;
    default:
        buf[x->n0++] = code;
        break;
    }
}
#endif
