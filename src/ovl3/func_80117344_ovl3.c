#include "common.h"

typedef struct { u32 w0, w1; } Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

extern Gfx D_F3748[];
extern Gfx D_F3780[];
extern Gfx D_F37B0[];

s32 func_800E06D8_ovl1(Gfx **, s32);

/* func_80117344_ovl3 - name: drawAnimationFrame(gfx, frame, y)
 *
 * Draws frame frame of picture 0x65 (16 x 16 pixels each, one under another) at x 0x79 to 0x91 and height y.
 */
void func_80117344_ovl3(Gfx **arg0, s32 frame, s32 y) {
    Gfx *g = *arg0;

    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
    func_800E06D8_ovl1(&g, 0x65);
    GW(g++, 0x02180000, VXY(0x79, y + 16));
    GW(g++, 0x02180002, VXY(0x79, y));
    GW(g++, 0x02180004, VXY(0x91, y + 16));
    GW(g++, 0x02180006, VXY(0x91, y));
    GW(g++, 0x02140000, VST(0, frame * 16));
    GW(g++, 0x02140002, VST(15, frame * 16));
    GW(g++, 0x02140004, VST(0, frame * 16 + 15));
    GW(g++, 0x02140006, VST(15, frame * 16 + 15));
    GW(g++, 0x07000206, 0x00000604);
    GW(g++, 0xDE000000, D_F37B0);
    *arg0 = g;
}
