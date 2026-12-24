#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | (((u32)((x) << 18) >> 16) << 16))

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF42C_ovl1 */
s32 func_800DF42C_ovl1(s32, s32);
#endif
extern u16 D_80148DE0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares the lists D_80148E10 and D_800F3780 */
extern u8 D_148E10[];
extern u8 D_F3780[];
#endif

/* func_80117CCC_ovl3 - name: drawTiledPicture(gfx, index, time, out)
 *
 * Draws the picture of D_80148DE0[index] as 5 x 8 tiles of 96 x 30 pixels from overlay 1's cache rows
 * (func_800DF42C_ovl1; the first row holds the palette and then the first tile), each tile fading in by time (or out
 * when out is set) a little after the one before (inferred: a full-screen picture that appears tile by tile).
 */
void func_80117CCC_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
#ifdef TARGET_PC
    /* PC: the rows of the picture that func_800DF42C_ovl1 hands out are addresses (an s32 on the N64). */
    u8 *tex;
#else
    s32 tex;
#endif
    s32 n;
    s32 row;
    s32 col;
    s32 alpha;

    tex = func_800DF42C_ovl1(D_80148DE0[arg1], 0);
    if (tex != 0) {
#ifdef TARGET_PC
        /* PC: the lists' and the palette's addresses go into the commands whole, through port.h's port_dl_write_addr;
         * the N64 writes their physical addresses. */
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call overlay 1's list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_80148E10); /* DL: call overlay 3's list D_80148E10 */
        port_dl_write_addr(g++, 0xFD100000, tex);        /* SETTIMG: the palette, 16-bit, at the row's start */
#else
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_148E10);
        GW(g++, 0xFD100000, tex - 0x80000000);
#endif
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
#ifdef TARGET_PC
                        /* PC: the texels' address through port_dl_write_addr, as above. */
                        port_dl_write_addr(g++, 0xFD500000, tex); /* SETTIMG: the texels (colour index, loaded as 16-bit) */
#else
                        GW(g++, 0xFD500000, tex - 0x80000000);
#endif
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
