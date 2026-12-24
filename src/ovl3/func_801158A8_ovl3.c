#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
Img *func_800DF3BC_ovl1(u8 *, s32);
extern u8 D_F3748[];

/* func_801158A8_ovl3 - name: drawTextSqueezed(gfx, text, x, y, maxWidth, flags)
 *
 * Draws text through overlay 1's cache (func_800DF3BC_ovl1) at (x, y), centred, right-aligned (flag 0x10) or
 * left-aligned (0x20), squeezed to 22 pixels a line of 15 when flag 1 or 2 is set or when it is wider than maxWidth;
 * flag 0x80 colours it. Returns the width it took, 0 for no text.
 */
s32 func_801158A8_ovl3(Gfx **arg0, u8 *text, s32 x, s32 y, s32 width, s32 flags) {
    Gfx *g = *arg0;
    Img *p;
    s32 w;
    s32 h;
    s32 scaled;
    s32 left;

    if (text == NULL) {
        return 0;
    }
    p = func_800DF3BC_ovl1(text, ((flags & 0x40) ? 0x31 : 0) | 0x30 | ((flags & 1) ? 0x8000 : 0));
    if (p == NULL) {
        return 0;
    }
    scaled = 0;
    if (flags & 2) {
        scaled = 1;
        w = p->unk10 * 22 / p->unkE;
        h = 15;
    } else if (flags & 1) {
        scaled = 1;
        w = p->unk10 * 22 / p->unkE;
        h = 15;
    } else {
        w = p->unk10;
        h = p->unkE;
    }
    if (width < w) {
        scaled = 1;
        w = width;
    }
    if (flags & 0x20) {
        left = x;
    } else if (flags & 0x10) {
        left = x - w;
    } else {
        left = x - w / 2;
    }
    if (flags & 0x80) {
        GW(g++, 0xFA000000, 0xD60006FF);
    } else {
        GW(g++, 0xFA000000, 0xFF);
    }
    if (!scaled) {
        GW(g++, 0xE3000C00, 0);
        func_800DACD8_ovl1(&g, p->unk4, 0, left, y - h / 2, p->unkC, p->unkE, p->unkC, p->unkE);
    } else {
        GW(g++, 0xDE000000, D_F3748);
        GW(g++, 0xE3000C00, 0x80000);
        func_800DB9E8_ovl1(&g, p->unk4, 0, left, y - h / 2, p->unk10, p->unkE, w, h, p->unkC);
    }
    *arg0 = g;
    return w;
}
