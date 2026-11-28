#include "common.h"

extern s32 D_8008D284;
typedef struct Ent { u8 p0[4]; s32 f4; u8 p8[0x70]; s32 f78; u8 p7c[0x13C - 0x7C]; } Ent;
extern Ent *D_8008D28C;
typedef struct BS { u8 *buf; u8 size; u8 bit; u16 pos; } BS;

s32 func_800266E4(BS *s, u32 val, s32 n) {
    s32 pad[2];
    if (n != 0) {
        u8 bit = s->bit;
        u16 pos = s->pos;
        u32 nb = (u32)(bit + n + 7) >> 3;
        u32 i;
        u8 *p;
        if (s->size < pos + nb) return -1;
        val <<= bit;
        i = 0;
        p = s->buf + pos;
        if (nb != 0) {
            do {
                i++;
                *p |= val;
                val >>= 8;
                p++;
            } while (i < nb);
        }
        s->pos = s->pos + ((u32)(s->bit + n) >> 3);
        s->bit = (s->bit + n) & 7;
    }
    {
        s32 t = ((s->size - s->pos) << 3) + 8;
        return t - s->bit;
    }
}

s32 func_800276F8(s32 arg0) {
    s32 pad[2];
    s32 r = 0, i = 0;
    Ent *e = D_8008D28C;
    if (D_8008D284 > 0) {
        do {
            if (e->f4 != 0) {
                if (e->f78 != 0) {
                    if (!(arg0 & 1)) { i++; goto next; }
                    goto inc;
                } else {
                    if (arg0 & 2) {
inc:
                        r++;
                    }
                    goto adv;
                }
            } else {
adv:
                i++;
            }
next:
            e++;
        } while (i < D_8008D284);
    }
    return r;
}
