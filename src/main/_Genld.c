#include "common.h"

/* Originally func_8003F634 (its address name in decompdecomp's split assembly); the name _Genld comes from decompdecomp's symbol list. */

typedef struct Pft {
    union { long long ll; double ld; } v;
    char *s;
    s32 n0, nz0, n1, nz1, n2, nz2, prec, width;
    u32 nchar;
    u32 flags;
    char qual;
} Pft;
extern char D_80056660[];
void *func_8003D7E4(void *, const void *, u32);

void _Genld(Pft *px, char code, u8 *p, s16 nsig, s16 xexp) {
    const u8 point = '.';

    if (nsig <= 0) {
        nsig = 1;
        p = (u8 *)D_80056660;
    }
    if (code == 'f' || ((code == 'g' || code == 'G') && -4 <= xexp && xexp < px->prec)) {
        xexp++;
        if (code != 'f') {
            if (!(px->flags & 8) && nsig < px->prec) px->prec = nsig;
            if ((px->prec -= xexp) < 0) px->prec = 0;
        }
        if (xexp <= 0) {
            px->s[px->n1++] = '0';
            if (0 < px->prec || px->flags & 8) px->s[px->n1++] = point;
            if (px->prec < -xexp) xexp = -px->prec;
            px->nz1 = -xexp;
            px->prec += xexp;
            if (px->prec < nsig) nsig = px->prec;
            func_8003D7E4(&px->s[px->n1], p, px->n2 = nsig);
            px->nz2 = px->prec - nsig;
        } else if (nsig < xexp) {
            func_8003D7E4(&px->s[px->n1], p, nsig);
            px->n1 += nsig;
            px->nz1 = xexp - nsig;
            if (0 < px->prec || px->flags & 8) {
                px->s[px->n1] = point;
                ++px->n2;
            }
            px->nz2 = px->prec;
        } else {
            func_8003D7E4(&px->s[px->n1], p, xexp);
            px->n1 += xexp;
            nsig -= xexp;
            if (0 < px->prec || px->flags & 8) px->s[px->n1++] = point;
            if (px->prec < nsig) nsig = px->prec;
            func_8003D7E4(&px->s[px->n1], p + xexp, nsig);
            px->n1 += nsig;
            px->nz1 = px->prec - nsig;
        }
    } else {
        if (code == 'g' || code == 'G') {
            if (nsig < px->prec) px->prec = nsig;
            if (--px->prec < 0) px->prec = 0;
            code = code == 'g' ? 'e' : 'E';
        }
        px->s[px->n1++] = *p++;
        if (0 < px->prec || px->flags & 8) px->s[px->n1++] = point;
        if (0 < px->prec) {
            if (px->prec < --nsig) nsig = px->prec;
            func_8003D7E4(&px->s[px->n1], p, nsig);
            px->n1 += nsig;
            px->nz1 = px->prec - nsig;
        }
        p = (u8 *)&px->s[px->n1];
        *p++ = code;
        if (0 <= xexp) {
            *p++ = '+';
        } else {
            *p++ = '-';
            xexp = -xexp;
        }
        if (100 <= xexp) {
            if (1000 <= xexp) {
                *p++ = xexp / 1000 + '0';
                xexp %= 1000;
            }
            *p++ = xexp / 100 + '0';
            xexp %= 100;
        }
        *p++ = xexp / 10 + '0';
        xexp %= 10;
        *p++ = xexp + '0';
        px->n2 = p - (u8 *)&px->s[px->n1];
    }
    if ((px->flags & 0x14) == 0x10) {
        s32 n = px->n0 + px->n1 + px->nz1 + px->n2 + px->nz2;
        if (n < px->width) px->nz0 = px->width - n;
    }
}
