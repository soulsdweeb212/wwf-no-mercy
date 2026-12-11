#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DACD8_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32);
void func_800DB9E8_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);
extern u8 D_F3780[];

/* Draws the picture arg1 (a TEX picture, func_800E0680_ovl1) at (arg2, arg3), at arg4 / 256 of its size; an arg4 of
 * 0 draws nothing. It calls overlay 1's render settings for pictures (the display list D_F3780, 0x800F3780) and loads
 * the palette: 16 entries for a 4-bit picture, 256 for an 8-bit one (header byte +0x08). With flag 0x20 of arg6 the
 * picture is drawn at its own size with texture rectangles (texture perspective off, func_800DACD8_ovl1); otherwise
 * scaled, its width also by 480 / 320, with texture perspective on (func_800DB9E8_ovl1). Flags 0x800 and 0x400 centre
 * it on arg2 and arg3; 0x100 and 0x200 put its right or bottom edge there. */
void func_800DC3C0_ovl1(Gfx **arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, u16 arg6) {
    s32 img;
    s32 pal;
    Gfx *g = *arg0;
    Tex *p = func_800E0680_ovl1(arg1, &img, &pal);
    s32 w;
    s32 h;

    if (p == NULL) {
        return;
    }
    if (arg4 != 0) {
        if (arg6 & 0x20) {
            w = p->unk4;
        } else {
            w = p->unk4 * arg4 / 256 * 480 / 320;
        }
        h = p->unk6 * arg4 / 256;
        if (arg6 & 0x800) {
            arg2 -= w / 2;
        } else if (arg6 & 0x100) {
            arg2 -= w;
        }
        if (arg6 & 0x400) {
            arg3 -= h / 2;
        } else if (arg6 & 0x200) {
            arg3 -= h;
        }
        GW(g++, 0xDE000000, D_F3780);
        switch (p->unk8) {
        case 4:
            GW(g++, 0xFD100000, pal - 0x80000000);
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x0703C000);
            GW(g++, 0xE7000000, 0);
            break;
        case 8:
            GW(g++, 0xFD100000, pal - 0x80000000);
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x073FC000);
            GW(g++, 0xE7000000, 0);
            break;
        }
        if (arg6 & 0x20) {
            GW(g++, 0xE3000C00, 0);
            func_800DACD8_ovl1(&g, img, p->unk8 == 8, arg2, arg3, p->unk4, p->unk6, p->unk4, p->unk6);
        } else {
            GW(g++, 0xE3000C00, 0x80000);
            func_800DB9E8_ovl1(&g, img, p->unk8 == 8, arg2, arg3, p->unk4, p->unk6, w, h, p->unk4);
        }
        *arg0 = g;
    }
}
