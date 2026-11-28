#include "common.h"

typedef struct BS { u8 *buf; u8 size; u8 bit; u16 pos; } BS;
u32 func_80026798(BS *s, u32 n) {
    u32 r = 0;
    if (n != 0) {
        u32 i = 0;
        u32 nb = (s->bit + n + 7) >> 3;
        u8 *p = s->buf + s->pos;
        if (r < nb) {
            do {
                r |= *p++ << (i++ * 8);
            } while (i < nb);
        }
        r >>= s->bit;
        r &= ~(-1 << n);
        s->pos += (s->bit + n) >> 3;
        s->bit = (s->bit + n) & 7;
    }
    return r;
}
