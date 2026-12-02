#include "common.h"

/* Originally func_8003EF00 (its address name in decompdecomp's split assembly); the name _Litob comes from decompdecomp's symbol list. */

typedef struct {
    s64 quot;
    s64 rem;
} lldiv_t;
typedef struct {
    s64 ll;
    char *s;
    s32 n0;
    s32 nz0;
    s32 n1;
    char p18[0xC];
    s32 prec;
    s32 width;
    char p2c[4];
    s32 flags;
} Pft;
extern char D_80054CF0[];
extern char D_80054D04[];
extern lldiv_t lldiv(s64, s64);
extern void func_8003D7E4(char *, char *, s32);

void _Litob(Pft *px, s8 code)
{
    char buf[0x18];
    char *digs;
    s32 base;
    s32 i;
    u64 ullval;

    digs = (code == 'X') ? D_80054D04 : D_80054CF0;
    base = (code == 'o') ? 8 : ((code != 'x' && code != 'X') ? 10 : 16);
    i = 0x18;
    ullval = px->ll;
    if ((code == 'd' || code == 'i') && px->ll < 0) {
        ullval = -ullval;
    }
    if (ullval != 0 || px->prec != 0) {
        buf[--i] = digs[ullval % base];
    }
    px->ll = ullval / base;
    while (px->ll > 0 && i > 0) {
        lldiv_t qr = lldiv(px->ll, base);
        px->ll = qr.quot;
        buf[--i] = digs[qr.rem];
    }
    px->n1 = 0x18 - i;
    func_8003D7E4(px->s, buf + i, px->n1);
    if (px->n1 < px->prec) {
        px->nz0 = px->prec - px->n1;
    }
    if (px->prec < 0 && (px->flags & 0x14) == 0x10) {
        if ((i = px->width - px->n0 - px->nz0 - px->n1) > 0) {
            px->nz0 += i;
        }
    }
}
