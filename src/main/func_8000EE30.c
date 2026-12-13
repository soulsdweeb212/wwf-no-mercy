#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
#endif
typedef struct T {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    s8 unk3;
    s32 unk4;
    s16 w;
    s16 h;
#ifdef TARGET_PC
    /* PC: the record is a model part (port.h's ModelPart), with five addresses. A command's word is as wide as a
     * pointer, so a 32-bit word is cast to u32, and an address goes through DL_ADDR. */
    s32 unkC;
    void *unk10;
    void *unk14;
    Gfx *gfx;
    Gfx *unk1C;
    u8 *unk20;
    u16 *unk24;
} T;
_Static_assert(offsetof(T, gfx) == offsetof(ModelPart, dl) && offsetof(T, unk24) == offsetof(ModelPart, pal),
               "T's layout");
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define GFX_ADDR(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = DL_ADDR(p); }
#else
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Gfx *gfx;
    s32 unk1C;
    u8 *unk20;
    u32 unk24;
} T;
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#endif

void func_8000EE30(T *t, s32 alpha) {
    Gfx *gfx = t->gfx;
    s32 fmt = t->unk20[4];
    s32 siz = t->unk20[5];
    s32 ws = t->unk20[6];
    s32 hs = t->unk20[7];
    s32 dxt;
    s32 lrs;

    t->w = 1 << ws;
    t->h = 1 << hs;
    if (t->unk14 != 0 && t->unk2 < 9) {
        GFX(gfx++, 0x03000000 | ((t->unk3 * 2) & 0xFFFF), ((t->unk3 + t->unk2) * 2) & 0xFFFF);
    }
    GFX(gfx++, 0xE200001C, 0x504240);
    GFX(gfx++, 0xFA000000, 0x08080800 | (alpha & 0xFF));
    GFX(gfx++, 0xFCFFB3FF, 0xFF65FEFF);
    GFX(gfx++, 0xE3000A01, 0);
    GFX(gfx++, 0xE3001001, 0x8000);
#ifdef TARGET_PC
    GFX_ADDR(gfx++, 0xFD100000, t->unk24);
#else
    GFX(gfx++, 0xFD100000, t->unk24 - 0x80000000);
#endif
    GFX(gfx++, 0xE8000000, 0);
    GFX(gfx++, 0xF5000100, 0x07000000);
    GFX(gfx++, 0xE6000000, 0);
    GFX(gfx++, 0xF0000000, 0x0703C000);
    GFX(gfx++, 0xE7000000, 0);
#ifdef TARGET_PC
    GFX_ADDR(gfx++, 0xFD500000, t->unk20 + 8);
#else
    GFX(gfx++, 0xFD500000, (u32)t->unk20 + 0x80000008);
#endif
    GFX(gfx++, 0xF5500000, (7 << 24) | ((siz & 3) << 18) | ((hs & 0xF) << 14) | ((fmt & 3) << 8) | ((ws & 0xF) << 4));
    GFX(gfx++, 0xE6000000, 0);
    {
        Gfx *_g = gfx++;
        _g->w0 = 0xF3000000;
        dxt = t->w / 16 > 0 ? t->w / 16 + 0x7FF : 0x800;
        lrs = ((t->w * t->h + 3) >> 2) - 1;
        if (lrs >= 0x800) {
            lrs = 0x7FF;
        }
        _g->w1 = (7 << 24) | ((lrs & 0xFFF) << 12) | ((t->w / 16 > 0 ? dxt / (t->w / 16) : dxt) & 0xFFF);
    }
    GFX(gfx++, 0xE7000000, 0);
    GFX(gfx++, 0xF5400000 | ((((t->w >> 1) + 7) >> 3 & 0x1FF) << 9), ((siz & 3) << 18) | ((hs & 0xF) << 14) | ((fmt & 3) << 8) | ((ws & 0xF) << 4));
    GFX(gfx++, 0xF2000000, (((t->w - 1) * 4 & 0xFFF) << 12) | ((t->h - 1) * 4 & 0xFFF));
    if (t->unk1C != 0) {
#ifdef TARGET_PC
        GFX_ADDR(gfx++, 0xDE010000, t->unk1C);
#else
        GFX(gfx++, 0xDE010000, t->unk1C - 0x80000000);
#endif
    } else {
        GFX(gfx++, 0xDF000000, 0);
    }
}
