#include "common.h"

typedef struct {
    s32 left, right;
} Margin;

extern Margin D_8016D0D0[7][16];

u8 func_80144904_ovl5(u8 *image, s32 x, s32 y);

/* Measures the margins of one row of 16 x 16 characters. */
void func_80144BA4_ovl5(u8 *image, s32 row) {
    s32 i, x, y, right, left;

    for (i = 0; i < 16; i++) {
        Margin *m = &D_8016D0D0[row][i];

        left = 16;
        right = -1;
        for (y = 0; y < 16; y++) {
            for (x = 0; x < 16; x++) {
                if (func_80144904_ovl5(image, i * 16 + x, y) != 1) {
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
            left = 5;
            right = 10;
        }
        m->left = left;
        m->right = 15 - right;
    }
}
