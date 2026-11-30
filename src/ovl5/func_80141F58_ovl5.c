#include "common.h"

typedef struct {
    u8 *unk0;
    u16 *unk4;
} Image;

/* Turns a 16-colour palette into intensities (low byte; high byte 0xFF); returns the largest red, green and blue as ARGB. */
u32 func_80141F58_ovl5(Image *arg0, s32 arg1) {
    s32 i;
    u16 *p;
    s16 maxR;
    s16 maxG;
    s16 maxB;
    s16 c;
    s16 r;
    s16 g;
    s16 b;
    s16 n;
    f32 scale;

    /* p is set in both arms: the ROM loads the constants in that order */
    if (arg1 == 1) {
        scale = 0.5f;
        p = arg0->unk4;
    } else {
        scale = 0.333333f;
        p = arg0->unk4;
    }
    maxR = maxG = maxB = 0;
    for (i = 0; i < 0x10; i++, p++) {
        c = *p;
        r = (c >> 11) & 0x1F;
        g = (c >> 6) & 0x1F;
        b = (c >> 1) & 0x1F;
        if (maxR < r) {
            maxR = r;
        }
        if (maxG < g) {
            maxG = g;
        }
        if (maxB < b) {
            maxB = b;
        }
        n = (r + g * 0.7f + b * 0.3f) * scale * 8.0f;
        if (n > 0xFF) {
            n = 0xFF;
        }
        n |= 0xFF00;
        *p = n;
    }
    return 0xFF000000 | (maxR << 19) | (maxG << 11) | (maxB << 3);
}
