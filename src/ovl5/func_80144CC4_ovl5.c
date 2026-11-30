#include "common.h"

typedef struct {
    s32 left, right;
} Margin;

typedef struct {
    u8 *image;
    u16 *palette;
} Font;

extern Margin D_8016D450[22][5];

u8 func_80144904_ovl5(u8 *image, s32 x, s32 y);

/* Measures the margins of the 24 x 24 characters. */
void func_80144CC4_ovl5(Font *font) {
    u8 *image = font->image + 8;
    s32 row, i, x, y, right, left;

    for (row = 0; row < 22; row++) {
        for (i = 0; i < 5; i++) {
            Margin *m = &D_8016D450[row][i];

            left = 24;
            right = -1;
            for (y = 0; y < 24; y++) {
                for (x = 0; x < 24; x++) {
                    if (func_80144904_ovl5(image, (row % 2 * 5 + i) * 24 + x, row / 2 * 24 + y) != 1) {
                        if (x < left) {
                            left = x;
                        }
                        if (right < x) {
                            right = x;
                        }
                    }
                }
            }
            if (right < left) {
                left = 7;
                right = 16;
            }
            m->left = left;
            m->right = 23 - right;
        }
    }
}
