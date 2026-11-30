#include "common.h"

extern s32 D_8016D8A0;
extern s32 D_8016D8A4;
extern s32 D_8016D8BC;
extern s32 D_8016D8C0;
extern s32 D_8016D8C8;
extern s32 D_8016D8D8;
extern s32 D_8016D8DC;
extern u8 D_8016D8E8;

s32 func_801409D4_ovl5();

/* Scroll bar of the list: moves the handle, hides the arrow at the first / last page. */
void func_80146844_ovl5(void) {
    s32 half, size, top, bottom, range, n, y;

    if (D_8016D8E8 == 0) {
        return;
    }
    half = D_8016D8C8 >> 1;
    size = (D_8016D8C8 * D_8016D8A4 / D_8016D8A0) >> 1;
    top = size - half + 2;
    bottom = half - size;
    range = ~top + bottom; /* bottom - top - 1 */
    n = D_8016D8A0 - D_8016D8A4;
    if (n == 0) {
        return;
    }
    y = D_8016D8D8 * range / n + top + D_8016D8C0;
    if (D_8016D8D8 == 0) {
        func_801409D4_ovl5(2, 0x14, 0, 0x80, 0, 0);
    } else {
        func_801409D4_ovl5(2, 0x14, 0, 0x8005, 0, 0);
    }
    if (D_8016D8DC == D_8016D8A0 - 1) {
        func_801409D4_ovl5(2, 0x15, 0, 0x80, 0, 0);
    } else {
        func_801409D4_ovl5(2, 0x15, 0, 0x8005, 0, 0);
    }
    func_801409D4_ovl5(2, 0x12, 2, D_8016D8BC, y, 0);
}
