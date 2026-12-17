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

void func_8000A3B8(Gfx **);
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
Img *func_800DF3BC_ovl1(s32, s32);

/* func_800DC6F0_ovl1 - name: drawText(gfx, text, x, y, fade, textFlags, place)
 *
 * Draws a text (a number when the key is not a text) at x, y: finds it in the cache, loads the texts' palette and
 * draws its image as a textured rectangle (func_800DACD8_ovl1). place moves the point: 0x800 centres it across,
 * 0x400 down, 0x100 puts the text's right edge there, 0x200 its bottom edge; 0x10 adds 0x8000 to the text's flags.
 *
 * Worth knowing:
 *   - The last argument of func_800DACD8_ovl1, height * (0x200 - fade) / 255, scales the drawn height (inferred).
 */
void func_800DC6F0_ovl1(Gfx **arg0, s32 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, u16 arg6) {
    Gfx *g = *arg0;
    s16 x = arg2;
    s16 y = arg3;
    u16 flags = arg5;
    Img *p;

    if (arg6 & 0x10) {
        flags |= 0x8000;
    }
    if (arg1 >= 0) {
        arg1 |= 0xC0000000;
    }
    p = func_800DF3BC_ovl1(arg1, flags);
    if (p != NULL) {
        func_8000A3B8(&g);
        if (arg6 & 0x800) {
            x = arg2 - p->unk10 / 2;
        }
        if (arg6 & 0x400) {
            y = arg3 - p->unkE / 2;
        }
        if (arg6 & 0x100) {
            x -= p->unk10;
        }
        if (arg6 & 0x200) {
            y -= p->unkE;
        }
        GW(g++, 0xE3000C00, 0);
        func_800DACD8_ovl1(&g, p->unk4, 0, x, y, p->unkC, p->unkE, p->unkC, p->unkE * (0x200 - arg4) / 255);
        *arg0 = g;
    }
}
