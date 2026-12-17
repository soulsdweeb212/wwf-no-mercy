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

typedef struct {
    u8 pad0[0xE4];
    u16 unkE4;
    u8 padE6[6];
    s16 unkEC;
} Unk80112454;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8000A3B8(Gfx **);
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
Img *func_800DF3BC_ovl1(s8 *, s32);
s8 *func_80112308_ovl2(s32);
extern u8 D_F3748[];
extern u8 D_F3780[];

/* func_80112454_ovl2 - name: drawCenteredText(gfx, picture)
 *
 * Draws the text func_80112308_ovl2 gives for +0xEC, centred on the screen and scaled by +0xE4 (0x100: its own size),
 * with func_800DB9E8_ovl1.
 */
void func_80112454_ovl2(Gfx **arg0, Unk80112454 *arg1) {
    Gfx *g = *arg0;
    Img *p = func_800DF3BC_ovl1(func_80112308_ovl2(arg1->unkEC), 0x8104);
    s32 w;
    s32 h;

    if (p != NULL) {
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
        GW(g++, 0xFA000000, 0xFF);
        GW(g++, 0xFB000000, 0);
        func_8000A3B8(&g);
        w = p->unk10 * 0x1E0 / 320 * arg1->unkE4 / 256;
        h = p->unkE * arg1->unkE4 / 256;
        func_800DB9E8_ovl1(&g, p->unk4, 0, (0x1E0 - w) / 2, (0xF0 - h) / 2, p->unk10, p->unkE, w, h, p->unkC);
    }
    *arg0 = g;
}
