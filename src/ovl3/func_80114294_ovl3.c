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

Tex *func_800E06D8_ovl1(Gfx **, s32);
extern u8 D_F3748[];
extern u8 D_F3780[];

/* func_80114294_ovl3 - name: drawPictureRect(gfx, id, x0, y0, x1, y1, alpha)
 *
 * Draws picture id (func_800E06D8_ovl1 loads it) stretched over (x0, y0) to (x1, y1) at alpha, with overlay 1's lists
 * at 0x800F3780 and 0x800F3748 (the C names them by their physical addresses, D_F3780 and D_F3748) and its four
 * vertices; picture 0x45A0 also gets the colour 0x270055 (inferred: a tint).
 */
void func_80114294_ovl3(Gfx **arg0, u16 id, s32 x0, s32 y0, s32 x1, s32 y1, u8 alpha) {
    Gfx *g = *arg0;
    Tex *tex;

    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
    GW(g++, 0xFB000000, 0xFF);
    if ((id) == 0x45A0) {
        GW(g++, 0xFA000000, alpha | 0x27005500);
    } else {
        GW(g++, 0xFA000000, alpha);
    }
    GW(g++, 0xE200001C, 0x504240);
    tex = func_800E06D8_ovl1(&g, id);
    if (tex != NULL) {
        GW(g++, 0x02180000, VXY(x0, y0));
        GW(g++, 0x02180002, VXY(x1, y0));
        GW(g++, 0x02180004, VXY(x0, y1));
        GW(g++, 0x02180006, VXY(x1, y1));
        GW(g++, 0x02140000, 0);
        GW(g++, 0x02140002, tex->unk4 << 21);
        GW(g++, 0x02140004, (u32)(tex->unk6 << 21) >> 16);
        GW(g++, 0x02140006, ((u32)(tex->unk6 << 21) >> 16) | (tex->unk4 << 21));
        GW(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
