#include "common.h"

u8 *func_800DF3BC_ovl1(u8 *, s32);

static inline u8 *hdr(u8 *a, u8 **b, u8 **c) {
    u8 *p = a + 0x10;
    *c = p;
    p += *(u16 *)(a + 0xA) * 2;
    *b = p;
    return a;
}

/* Finds the picture a (func_800DF3BC_ovl1) and returns its header, or 0 when it is not there; sets *c to its palette
 * and *b to its texels. A TEX picture: a 16-byte header ("TEX" and a zero byte; +0x04 the width and +0x06 the height,
 * u16s; +0x08 the bits per texel, 4 or 8; +0x0A the palette's entries, a u16), then the palette, 2 bytes per entry,
 * then the texels row by row. */
u8 *func_800E0680_ovl1(u8 *a, u8 **b, u8 **c) {
    u8 *v = func_800DF3BC_ovl1(a, 0);
    if (v == 0) {
        return 0;
    }
    return hdr(v, b, c);
}
