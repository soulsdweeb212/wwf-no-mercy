#include "common.h"

/* Originally func_8003F150 (its address name in decompdecomp's split assembly); the name _Ldtob comes from decompdecomp's symbol list. */

typedef struct {
    union {
        s64 ll;
        f64 ld;
    } v;
    char *s;
    s32 n0;
    s32 nz0;
    s32 n1;
    s32 nz1;
    s32 n2;
    s32 nz2;
    s32 prec;
    s32 width;
    u32 nchar;
    u32 flags;
    char qual;
} _Pft;
typedef struct {
    s32 quot;
    s32 rem;
} ldiv_t;
extern f64 D_80056600[];
extern char D_80056648[];
extern char D_8005664C[];
s16 _Ldunscale(s16 *pex, _Pft *px);
void _Genld(_Pft *px, char code, char *p, s16 nsig, s16 xexp);
ldiv_t ldiv(s32 num, s32 denom);
#ifndef TARGET_PC /* on PC, the code uses the compiler's own memcpy (below) */
void *memcpy(void *, const void *, u32);
#endif

/* _Ldtob - name: _Ldtob(px, code)
 *
 * libultra's conversion of a double to text for printf's %e, %E, %f, %g and %G: takes the value in px->v.ld, works
 * out its digits and decimal exponent, and writes the digits into px->s for _Putfld to lay out. A missing precision
 * becomes 6 (1 for %g when it is 0). Infinity and NaN are written as 3-letter words (D_80056648, D_8005664C).
 *
 * Terms:
 *   px   the record of one conversion (Pft): its value, its text buffer s, its field counts, precision and flags.
 *
 * Worth knowing:
 *   - Called only by _Putfld. _Ldunscale splits the value into its binary exponent first.
 */
void _Ldtob(_Pft *px, char code) {
    char buff[0x20];
    char *p;
    f64 ldval;
    s16 err;
    s16 nsig;
    s16 xexp;

    p = buff;
    ldval = px->v.ld;
    if (px->prec < 0) {
        px->prec = 6;
    } else if (px->prec == 0 && (code == 'g' || code == 'G')) {
        px->prec = 1;
    }
    err = _Ldunscale(&xexp, px);
    if (err > 0) {
#ifdef TARGET_PC
        /* PC: the compiler's own memcpy. The N64's compiler expands this call itself (no jal in the asm), and no game
         * file defines memcpy. */
        __builtin_memcpy(px->s, err == 2 ? D_80056648 : D_8005664C, px->n1 = 3);
#else
        memcpy(px->s, err == 2 ? D_80056648 : D_8005664C, px->n1 = 3);
#endif
        return;
    } else if (err == 0) {
        nsig = 0;
        xexp = 0;
    } else {
        if (ldval < 0) {
            ldval = -ldval;
        }
        {
            s32 i;
            s32 n;

            if ((xexp = xexp * 30103 / 100000 - 4) < 0) {
                n = (-xexp + 3) & ~3;
                xexp = -n;
                for (i = 0; n > 0; n >>= 1, i++) {
                    if ((n & 1) != 0) {
                        ldval *= D_80056600[i];
                    }
                }
            } else if (xexp > 0) {
                f64 factor = 1.0;

                xexp &= ~3;
                n = xexp;
                for (i = 0; n > 0; n >>= 1, i++) {
                    if ((n & 1) != 0) {
                        factor *= D_80056600[i];
                    }
                }
                ldval /= factor;
            }
        }
        {
            s32 gen = px->prec + (code == 'f' ? xexp + 10 : 6);

            if (gen > 0x13) {
                gen = 0x13;
            }
            *p++ = '0';
            while (gen > 0 && 0 < ldval) {
                s32 j;
                s32 lo = ldval;

                if ((gen -= 8) > 0) {
                    ldval = (ldval - lo) * 1e8;
                }
                for (p += 8, j = 8; lo > 0 && --j >= 0;) {
                    ldiv_t qr = ldiv(lo, 10);

                    *--p = qr.rem + '0';
                    lo = qr.quot;
                }
                while (--j >= 0) {
                    *--p = '0';
                }
                p += 8;
            }
            gen = p - &buff[1];
            for (p = &buff[1], xexp += 7; *p == '0'; p++) {
                --gen;
                --xexp;
            }
            nsig = px->prec + (code == 'f' ? xexp + 1 : (code == 'e' || code == 'E'));
            if (gen < nsig) {
                nsig = gen;
            }
            if (nsig > 0) {
                char drop = nsig < gen && '5' <= p[nsig] ? '9' : '0';
                s32 n;

                for (n = nsig; p[--n] == drop;) {
                    --nsig;
                }
                if (drop == '9') {
                    ++p[n];
                }
                if (n < 0) {
                    --p;
                    ++nsig;
                    ++xexp;
                }
            }
        }
    }
    _Genld(px, code, p, nsig, xexp);
}
