#include "common.h"

typedef struct {
    u8 *image;
    u16 *palette;
} Font;

u8 func_80144904_ovl5(u8 *image, s32 x, s32 y);
void func_80144938_ovl5(u8 *image, s32 x, s32 y, s32 texel);

/* Sets the palette and gives the letters of a 4-bit image an outline: every texel 1 (empty) next to a texel 0 becomes 2. */
void func_80144994_ovl5(Font *font, s32 width, s32 height) {
    u16 palette[16] = { 0xFFFF, 0, 1, 0x7801, 0x3F, 0, 0, 0, 0, 0, 0, 0, 0xBDEE, 0x7800, 0, 0 };
    u8 *image;
    u16 *dst;
    s32 x, y, i, j, r;

    for (dst = font->palette, y = 0; y < 16; y++, dst++) {
        *dst = palette[y];
    }
    image = font->image + 8;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            if (func_80144904_ovl5(image, x, y) == 1) {
                for (i = -1; i < 2; i++) {
                    r = 0;
                    for (j = -1; j < 2; j++) {
                        if (y + i >= 0 && y + i < height && x + j >= 0 && x + j < width && func_80144904_ovl5(image, x + j, y + i) == 0) {
                            r = 2;
                        }
                    }
                    if (r != 0) {
                        func_80144938_ovl5(image, x, y, r);
                        break;
                    }
                }
            }
        }
    }
}
