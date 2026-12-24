#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | (((u32)((x) << 18) >> 16) << 16))

s32 func_800DF42C_ovl1(s32, s32);
extern u16 D_80148DE0[];
extern u8 D_148E10[];
extern u8 D_F3780[];

/* func_80117CCC_ovl3 - name: drawTiledPicture(gfx, index, time, out)
 *
 * Draws the picture of D_80148DE0[index] as 5 x 8 tiles of 96 x 30 pixels from overlay 1's cache rows
 * (func_800DF42C_ovl1; the first row holds the palette and then the first tile), each tile fading in by time (or out
 * when out is set) a little after the one before (inferred: a full-screen picture that appears tile by tile).
 */
void func_80117CCC_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    s32 tex;
    s32 n;
    s32 row;
    s32 col;
    s32 alpha;

    tex = func_800DF42C_ovl1(D_80148DE0[arg1], 0);
    if (tex != 0) {
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_148E10);
        GW(g++, 0xFD100000, tex - 0x80000000);
        GW(g++, 0xE8000000, 0);
        GW(g++, 0xF5000100, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF0000000, 0x0703C000);
        GW(g++, 0xE7000000, 0);
        tex += 0x20;
        n = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 5; col++, n++) {
                if (arg3 != 0) {
                    alpha = arg2 + (col * 8 + n * 5) - 0x300;
                } else {
                    alpha = arg2 - (col * 8 + n * 5);
                }
                if (alpha < 0) {
                    alpha = 0;
                } else if (alpha >= 0x100) {
                    alpha = 0xFF;
                }
                if (alpha != 0) {
                    if (n != 0) {
                        tex = func_800DF42C_ovl1(D_80148DE0[arg1] + n, n);
                    }
                    if (tex != 0) {
                        GW(g++, 0xFA000000, alpha & 0xFF);
                        GW(g++, 0xFD500000, tex - 0x80000000);
                        GW(g++, 0xF5500000, 0x07000000);
                        GW(g++, 0xE6000000, 0);
                        GW(g++, 0xF3000000, 0x071DF200);
                        GW(g++, 0xE7000000, 0);
                        GW(g++, 0xF5400800, 0);
                        GW(g++, 0xF2000000, 0xFC074);
                        GW(g++, 0x02180000, VXY(col * 96, row * 30));
                        GW(g++, 0x02180002, VXY((col + 1) * 96, row * 30));
                        GW(g++, 0x02180004, VXY(col * 96, (row + 1) * 30));
                        GW(g++, 0x02180006, VXY((col + 1) * 96, (row + 1) * 30));
                        GW(g++, 0x07000206, 0x604);
                        GW(g++, 0xE7000000, 0);
                    }
                }
            }
        }
        *arg0 = g;
    }
}
