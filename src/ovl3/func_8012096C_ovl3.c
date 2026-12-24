#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

extern u16 D_800F612C[][2];
s32 func_800E0890_ovl1(s32 *, s32, s32, s32, s32, s32);
void func_8011CA60_ovl3(s32 *, Range *, Range *, s32, s32, s32, s32);

/* func_8012096C_ovl3 - name: drawBeltPictures(gfx, row, x, y)
 *
 * Draws one, two or three pictures side by side in the ranges (row 0x15: three of D_800F612C's rows 0 to 2; 0x16:
 * two; any other: row `row`), each picture's first texel row (func_800E0890_ovl1).
 *
 * Worth knowing:
 *   - D_800F612C is read two ways: here and in func_80120C00_ovl3 as a table of 4-byte rows at its own address
 *     (D_800F612C + row * 4), while func_80120D98_ovl3 reads the word as the address of 10-byte title rows and
 *     overlay 1's func_800E44C0_ovl1 frees it as a heap block. Which view these two functions meet is not known.
 */
void func_8012096C_ovl3(s32 *arg0, s32 arg1, Range *arg2, Range *arg3) {
    Range x;
    s32 g;
    s32 n;
    s32 w;
    s32 i;

    g = *arg0;
    switch (arg1) {
    case 0x15:
        arg1 = 0;
        n = 3;
        w = 0x18;
        break;
    case 0x16:
        arg1 = 0;
        n = 2;
        w = 0x20;
        break;
    default:
        n = 1;
        w = 0x40;
        break;
    }
    for (i = 0; i < n; i++) {
        if (func_800E0890_ovl1(&g, D_800F612C[arg1 + i][0], 1, 0, 6, 0) != 0) {
            x.min = arg2->min + (arg2->max - arg2->min) * i / n;
            x.max = arg2->min + (arg2->max - arg2->min) * (i + 1) / n;
            func_8011CA60_ovl3(&g, &x, arg3, 0x40 - w, 0, w + 0x3F, 0x1F);
        }
    }
    *arg0 = g;
}
