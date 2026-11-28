#include "common.h"

typedef struct {
    u8 p0[0xC]; s32 lim;
    u8 p10[4]; s32 time;
    u8 p18[0x38 - 0x18]; u8 *ptr;
    u8 p3c[0xA2 - 0x3C]; u16 cnt;
    u8 pA4[0xBC - 0xA4]; u8 val;
} S28ED8;

void func_80028ED8(S28ED8 *a) {
    S28ED8 *s = a;
    u16 t;
    u8 b;
    u32 h;
    do {
        s->time += 0x100;
        t = s->cnt - 1;
        s->cnt = t;
        if (t == 0) {
            b = *s->ptr++;
            if (b >= 0x80) {
                s->val = b & 0x7F;
                b = *s->ptr++;
                if (b >= 0x80) {
                    h = (b & 0x7F) << 8;
                    s->cnt = h;
                    h += 2;
                    s->cnt = *s->ptr++ + h;
                } else {
                    s->cnt = b + 2;
                }
            } else {
                s->val = b;
                s->cnt = 1;
            }
        }
    } while (s->time - s->lim < 0);
}
