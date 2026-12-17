#include "common.h"

u8 *func_800DF3BC_ovl1(u8 *, s32);

static inline u8 *hdr(u8 *a, u8 **b, u8 **c) {
    u8 *p = a + 0x10;
    *c = p;
    p += *(u16 *)(a + 0xA) * 2;
    *b = p;
    return a;
}

/* func_800E0680_ovl1 - name: findPicture(key, texels, palette)
 *
 * Finds the picture key in overlay 1's cache (func_800DF3BC_ovl1) and returns its header, with *texels and *palette
 * set as func_800E0660_ovl1 sets them; NULL when it is not loaded yet.
 *
 * Worth knowing:
 *   - Its C has a copy of func_800E0660_ovl1 (hdr) instead of a call, as the asm has.
 */
u8 *func_800E0680_ovl1(u8 *a, u8 **b, u8 **c) {
    u8 *v = func_800DF3BC_ovl1(a, 0);
    if (v == 0) {
        return 0;
    }
    return hdr(v, b, c);
}
