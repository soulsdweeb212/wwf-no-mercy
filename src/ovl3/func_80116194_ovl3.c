#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
} Tex;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Pic;

typedef struct {
    u8 pad0[0xD0];
    u8 unkD0;
} S800BD4D0;

extern S800BD4D0 D_800BD4D0;
extern Pic *D_801497FC[];
extern u8 D_F3748[];
extern u8 D_F3780[];
extern u8 D_14A568[];

Tex *func_800E06D8_ovl1(Gfx **, s32);
void func_800DB0D0_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_80116194_ovl3 - name: drawCardPictures(gfx, y, alpha)
 *
 * Draws the pictures of the card D_801497FC[D_800BD4D0 +0xD0] at height y: rows of {id, x, y, width, height} up to an
 * id of 0; a negative id draws a dark box (overlay 3's list at 0x8014A568, named D_14A568, at half alpha), any other
 * its picture. Returns
 * the end row's second number (inferred: the x where the names go).
 */
s32 func_80116194_ovl3(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *dl = *arg0;
    s32 n = D_800BD4D0.unkD0;
    Gfx *g = dl; /* g is in memory; the load of n stands between its first value and its store */
    Pic *e;
    s32 alpha;
    Tex *tex;

    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
    alpha = 0;
    e = D_801497FC[n];
    while (e->unk0 != 0) {
        if (e->unk0 < 0) {
            if (alpha != 0x80) {
                alpha = 0x80;
                GW(g++, 0xFA000000, (arg2 / 2) & 0xFF);
            }
            GW(g++, 0x02180000, VXY(e->unk2, arg1 + e->unk4));
            GW(g++, 0x02180002, VXY(e->unk6, arg1 + e->unk4));
            GW(g++, 0x02180004, VXY(e->unk2, arg1 + e->unk8));
            GW(g++, 0x02180006, VXY(e->unk6, arg1 + e->unk8));
            GW(g++, 0xDE000000, D_14A568);
        } else {
            if (alpha != 0xFF) {
                alpha = 0xFF;
                GW(g++, 0xFA000000, arg2 & 0xFF);
                GW(g++, 0xFC5196A3, 0x112CFE7F);
            }
            tex = func_800E06D8_ovl1(&g, e->unk0);
            if (tex != NULL) {
                s32 w = e->unk6 / 2;
                func_800DB0D0_ovl1(&g, 0, e->unk2 - w, arg1 + e->unk4, e->unk2 + w, arg1 + e->unk4 + e->unk8, 0, 0, tex->unk4, tex->unk6);
            }
        }
        e++;
    }
    if (alpha != 0xFF) {
        GW(g++, 0xFA000000, arg2 & 0xFF);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
    }
    *arg0 = g;
    return e->unk2;
}
