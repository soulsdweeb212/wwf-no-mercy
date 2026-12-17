#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;
#ifdef TARGET_PC
/* PC: Img is this file's view of a TextSlot (port_decls.h): from unk4 on, its fields lie where TextSlot's do. */
_Static_assert(offsetof(Img, unk4) == offsetof(TextSlot, image) && offsetof(Img, unk10) == offsetof(TextSlot, width),
               "Img follows TextSlot");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (u32)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); \
    _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); \
    gImmp1(pkt, 0xE1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); \
    gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007FF8 and func_8000805C (they take a line's address) */
s32 func_80007FF8(s32);
s32 func_8000805C(s32);
#endif
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 and func_800E0E04_ovl1 */
Img *func_800DF3BC_ovl1(s32, s32);
Img *func_800E0E04_ovl1(Gfx **, void *, s32);
#endif
extern u8 D_80103800[];

/* func_800EFCC4_ovl1 - name: drawTextChoice(gfx, text, x, y, select, centre)
 *
 * Draws the lines of text (up to 4, 24 apart; centre centres them on x). select & 0xF0: only line select & 3, growing
 * and fading by that amount; else every line (or only line ~select when select is negative) and the cursor
 * D_80103800 beside line select.
 */
#ifdef TARGET_PC
/* PC: arg1 is the address of the text, and str holds the addresses of its lines: pointers, s32 on the N64. */
void func_800EFCC4_ovl1(Gfx **arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Img *img[4];
    u8 *str[4];
    Gfx *g;
    Img *p;
    s32 max;
    s32 n;
    s32 i;
    s32 k;
    s32 a;
    s32 h;
    s32 y;
    s32 d;

    g = *arg0;
    n = func_8000805C(arg1);
    max = 0;
    str[0] = arg1;
    for (i = 0; i < n; i++) {
        if (i != 0) {
            str[i] = func_80007FF8(str[i - 1]);
        }
        /* the line's address is a pointer, which the key holds whole (port_decls.h, MenuKey) */
        img[i] = func_800DF3BC_ovl1(menu_key_text(str[i]), 0x8031);
        if (img[i] == NULL) {
            return;
        }
        if (max < img[i]->unkC) {
            max = img[i]->unkC;
        }
    }
    if (arg5 != 0) {
        arg2 -= max / 2;
    }
    a = arg4 & 0xF0;
    if (a != 0) {
        k = arg4 & 3;
        p = img[k];
        h = p->unkE * (a + 0x100) / 256;
        {
            s32 b = arg3 + k * 24;
            s32 t = h / 2 - 12;

            y = b - t;
        }
        GW(g++, 0xFA000000, (0xF0 - a) & 0xFF);
        func_800DACD8_ovl1(&g, p->unk4, 0, arg2, y, p->unkC, p->unkE, p->unk10, h);
    } else {
        for (i = 0, y = arg3; i < n; y += 24, i++) {
            if (arg4 >= 0 || arg4 == ~i) {
                func_800DACD8_ovl1(&g, img[i]->unk4, 0, arg2, y, img[i]->unkC, img[i]->unkE, img[i]->unk10, img[i]->unkE);
            }
        }
        /* the text's address goes into the key whole; the TextSlot that comes back is read through Img, which
         * follows its layout (above) */
        p = (Img *)func_800E0E04_ovl1(&g, menu_key_text(D_80103800), 0x8030);
        if (p != NULL) {
            gSPTextureRectangle(g++, (arg2 - 0x18) << 2, (arg3 + arg4 * 24) << 2, (arg2 - 0x18 + p->unkC) << 2, (arg3 + arg4 * 24 + p->unkE) << 2, 0, 0, 0, 0x400, 0x400);
        }
    }
    *arg0 = g;
}
#else
void func_800EFCC4_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Img *img[4];
    s32 str[4];
    Gfx *g;
    Img *p;
    s32 max;
    s32 n;
    s32 i;
    s32 k;
    s32 a;
    s32 h;
    s32 y;
    s32 d;

    g = *arg0;
    n = func_8000805C(arg1);
    max = 0;
    str[0] = arg1;
    for (i = 0; i < n; i++) {
        if (i != 0) {
            str[i] = func_80007FF8(str[i - 1]);
        }
        img[i] = func_800DF3BC_ovl1(str[i], 0x8031);
        if (img[i] == NULL) {
            return;
        }
        if (max < img[i]->unkC) {
            max = img[i]->unkC;
        }
    }
    if (arg5 != 0) {
        arg2 -= max / 2;
    }
    a = arg4 & 0xF0;
    if (a != 0) {
        k = arg4 & 3;
        p = img[k];
        h = p->unkE * (a + 0x100) / 256;
        {
            s32 b = arg3 + k * 24;
            s32 t = h / 2 - 12;

            y = b - t;
        }
        GW(g++, 0xFA000000, (0xF0 - a) & 0xFF);
        func_800DACD8_ovl1(&g, p->unk4, 0, arg2, y, p->unkC, p->unkE, p->unk10, h);
    } else {
        for (i = 0, y = arg3; i < n; y += 24, i++) {
            if (arg4 >= 0 || arg4 == ~i) {
                func_800DACD8_ovl1(&g, img[i]->unk4, 0, arg2, y, img[i]->unkC, img[i]->unkE, img[i]->unk10, img[i]->unkE);
            }
        }
        p = func_800E0E04_ovl1(&g, D_80103800, 0x8030);
        if (p != NULL) {
            gSPTextureRectangle(g++, (arg2 - 0x18) << 2, (arg3 + arg4 * 24) << 2, (arg2 - 0x18 + p->unkC) << 2, (arg3 + arg4 * 24 + p->unkE) << 2, 0, 0, 0, 0x400, 0x400);
        }
    }
    *arg0 = g;
}
#endif
