#include "common.h"

#ifdef TARGET_PC
/* PC: D_8016D8A4 to D_8016D8C8 are fields of the list D_8016D8A0 (port_decls.h's ScrollList); this file's
 * D_8016D8A0 is its count. */
#define D_8016D8A4 (D_8016D8A0.rows)
#define D_8016D8BC (D_8016D8A0.barX)
#define D_8016D8C0 (D_8016D8A0.barY)
#define D_8016D8C8 (D_8016D8A0.barHeight)
#else
extern s32 D_8016D8A0;
extern s32 D_8016D8A4;
extern s32 D_8016D8BC;
extern s32 D_8016D8C0;
extern s32 D_8016D8C8;
#endif
extern s32 D_8016D8D8;
extern s32 D_8016D8DC;
extern u8 D_8016D8E8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif

/* Scroll bar of the list: moves the handle, hides the arrow at the first / last page. */
void func_80146844_ovl5(void) {
    s32 half, size, top, bottom, range, n, y;

    if (D_8016D8E8 == 0) {
        return;
    }
    half = D_8016D8C8 >> 1;
#ifdef TARGET_PC
    /* PC: the list's count, as above. */
    size = (D_8016D8C8 * D_8016D8A4 / D_8016D8A0.count) >> 1;
#else
    size = (D_8016D8C8 * D_8016D8A4 / D_8016D8A0) >> 1;
#endif
    top = size - half + 2;
    bottom = half - size;
    range = ~top + bottom; /* bottom - top - 1 */
#ifdef TARGET_PC
    /* PC: the list's count, as above. */
    n = D_8016D8A0.count - D_8016D8A4;
#else
    n = D_8016D8A0 - D_8016D8A4;
#endif
    if (n == 0) {
        return;
    }
    y = D_8016D8D8 * range / n + top + D_8016D8C0;
    if (D_8016D8D8 == 0) {
        func_801409D4_ovl5(2, 0x14, 0, 0x80, 0, 0);
    } else {
        func_801409D4_ovl5(2, 0x14, 0, 0x8005, 0, 0);
    }
#ifdef TARGET_PC
    /* PC: the list's count, as above. */
    if (D_8016D8DC == D_8016D8A0.count - 1) {
#else
    if (D_8016D8DC == D_8016D8A0 - 1) {
#endif
        func_801409D4_ovl5(2, 0x15, 0, 0x80, 0, 0);
    } else {
        func_801409D4_ovl5(2, 0x15, 0, 0x8005, 0, 0);
    }
    func_801409D4_ovl5(2, 0x12, 2, D_8016D8BC, y, 0);
}
