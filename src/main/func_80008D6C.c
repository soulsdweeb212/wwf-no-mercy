#include "common.h"

s32 func_80008630(s32);
u8 *func_80008D50(s32);

s32 func_80008D6C(s32 arg0, u8 *dst, s32 x0, s32 y0, s32 stride, s32 flags) {
    u8 *glyph;
    s32 row, i, x;
    u32 v, t;
    u8 *row_dst;

    glyph = func_80008D50(func_80008630(arg0 & 0xFF));
    for (row = 0; row < 14; row++) {
        row_dst = dst + (stride * (y0 + row)) / 2;
        for (i = 0, x = x0; i < 20; ) {
            if (i & 1) {
                t = glyph[i / 2] & 0xF;
                if (x & 1) {
                    v = t;
                } else {
                    v = t << 4;
                }
            } else {
                v = glyph[i / 2] & 0xF0;
                if (x & 1) {
                    v >>= 4;
                }
            }
            row_dst[x >> 1] |= v;
            if (flags & 2) {
                x--;
                i--;
            } else {
                x++;
                i++;
            }
        }
        glyph += 12;
    }
    return 20;
}
