#include "common.h"

typedef struct { u32 w0, w1; } Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Gfx D_12E360[];
extern Gfx D_12E3A0[];
extern Gfx D_131398[];
extern Gfx D_F3748[];
extern Gfx D_F3780[];

void func_800DDEA4_ovl1(Gfx **, s32, s32, s32, s32);
u8 *func_80110820_ovl2(s32);

/* func_80112FBC_ovl2 - name: drawLetterbox(gfx)
 *
 * Draws picture 0xC5 across the middle of the screen (from y 0x18 to 0xD8) and fills the bars above and below it,
 * and a strip at the right edge, with func_800DDEA4_ovl1.
 */
void func_80112FBC_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;
    u8 *img;

    img = func_80110820_ovl2(0xC5);
    if (img != NULL) {
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
        GW(g++, 0xDE000000, D_131398);
        GW(g++, 0xDE000000, D_12E3A0);
        GW(g++, 0xFD500000, img + 0x80000030);
        GW(g++, 0xF5500000, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF3000000, 0x073FF100);
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xF5401000, 0);
        GW(g++, 0xF2000000, 0x001FC07C);
        GW(g++, 0x02180000, 0xFFC00060);
        GW(g++, 0x02180002, 0x07C00060);
        GW(g++, 0x02180004, 0xFFC00360);
        GW(g++, 0x02180006, 0x07C00360);
        GW(g++, 0x02140000, 0);
        GW(g++, 0x02140002, 0x10000000);
        GW(g++, 0x02140004, 0x00000400);
        GW(g++, 0x02140006, 0x10000400);
        GW(g++, 0x07000206, 0x00000604);
        GW(g++, 0xDE000000, D_12E360);
        GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
        func_800DDEA4_ovl1(&g, 0x1F0, 0, 0x1DF, 0xEF);
        func_800DDEA4_ovl1(&g, 0, 0, 0x1DF, 0x18);
        func_800DDEA4_ovl1(&g, 0, 0xD8, 0x1DF, 0xEF);
        *arg0 = g;
    }
}
