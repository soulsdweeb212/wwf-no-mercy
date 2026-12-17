#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 pad0[0x14];
    u16 unk14;
    u8 pad16[0xA6];
    u8 unkBC[10];
} S80097EC0;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (u32)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); \
    _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); \
    gImmp1(pkt, 0xE1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); \
    gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }
#define gDPSetScissor(pkt, mode, ulx, uly, lrx, lry) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(ulx) * 4.0F), 12, 12) | _SHIFTL((s32)((f32)(uly) * 4.0F), 0, 12); \
    _g->w1 = _SHIFTL(mode, 24, 2) | _SHIFTL((s32)((f32)(lrx) * 4.0F), 12, 12) | _SHIFTL((s32)((f32)(lry) * 4.0F), 0, 12); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 */
s32 func_800E06D8_ovl1(Gfx **, s32);
#endif
s32 func_800ECC70_ovl1(s32, s32);
s32 func_800ECCA0_ovl1(s32);
void func_800F1B00_ovl1(Gfx **, s32, s32, s32, u8 *);
extern S80097EC0 D_80097EC0;
extern u8 D_80106374[];
#ifndef TARGET_PC /* on PC, port_decls.h declares the display lists D_80102C90, D_80102CF8 and D_80102D38 */
extern u8 D_102C90[];
extern u8 D_102CF8[];
extern u8 D_102D38[];
#endif

/* func_800F1B90_ovl1 - name: drawRunGrid(gfx, x, y, alpha)
 *
 * Draws the grid of the run's rows sliding in by alpha: its frame (picture 0x4483), and with picture 0x1DB each row's
 * cells (D_80106374[row] of them, 32 wide) and marks: the current match (D_80097EC0 + 0x14), the cell in +0xBC, and
 * open cells (func_800ECCA0_ovl1), clipped to the grid.
 */
void func_800F1B90_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g;
    s32 x;
    s32 x2;
    s32 i;
    s32 j;
    s32 y;
    s32 id;
    s32 t;

    g = *arg0;
    x = 0x1E0 - arg3 * 0xE0 / 255;
    GW(g++, 0xFA000000, 0xFF);
    x2 = 0x1E0 - arg3 * 0x20 / 255;
    if (func_800E06D8_ovl1(&g, 0x4483) != 0) {
        GW(g++, 0x02180000, VXY(x - 4, 55));
        GW(g++, 0x02180002, VXY(x, 55));
        GW(g++, 0x02180004, VXY(x - 4, 195));
        GW(g++, 0x02180006, VXY(x, 195));
        GW(g++, 0x02180008, VXY(x2, 55));
        GW(g++, 0x0218000A, VXY(x2 + 4, 55));
        GW(g++, 0x0218000C, VXY(x2, 195));
        GW(g++, 0x0218000E, VXY(x2 + 4, 195));
#ifdef TARGET_PC
        /* PC: the display list's address goes through DL_ADDR. */
        port_dl_write_addr(g++, 0xDE000000, D_80102C90); /* DL: call the list D_80102C90 */
#else
        GW(g++, 0xDE000000, D_102C90);
#endif
    }
    if (func_800E06D8_ovl1(&g, 0x1DB) == 0) {
        return;
    }
#ifdef TARGET_PC
    /* PC: as above. */
    port_dl_write_addr(g++, 0xDE000000, D_80102CF8); /* DL: call the list D_80102CF8 */
#else
    GW(g++, 0xDE000000, D_102CF8);
#endif
    gDPSetScissor(g++, 0, x, 57, x2, 193);
    GW(g++, 0xFA000000, arg3 & 0xFF);
    y = arg2 + 0x10;
    i = 0;
    do {
        if (D_80097EC0.unkBC[i] != 0xFF) {
            func_800F1B00_ovl1(&g, arg1, y, D_80097EC0.unkBC[i], &D_80106374[i]);
        }
        y += 0x20;
        i++;
    } while (i < 9);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xE3000C00, 0);
    y = arg2;
    i = 0;
    do {
        if (D_80106374[i] != 0) {
            x = arg1 - (D_80106374[i] - 1) * 16;
            j = 0;
            while (j < D_80106374[i]) {
                id = func_800ECC70_ovl1(i, j);
                if (id == D_80097EC0.unk14) {
                    t = 8;
                } else if (j == D_80097EC0.unkBC[i] >> 4) {
                    t = 0x18;
                } else {
                    t = (func_800ECCA0_ovl1(id) != 0) * 16;
                }
                if (t != 0) {
                    gSPTextureRectangle(g++, x << 2, y << 2, (x + 0x20) << 2, (y + 0x10) << 2, 0, 0, t << 5, 0x200, 0x200);
                }
                x += 0x20;
                j++;
            }
        } else {
            break;
        }
        y += 0x20;
        i++;
    } while (i < 10);
#ifdef TARGET_PC
    /* PC: as above. */
    port_dl_write_addr(g++, 0xDE000000, D_80102D38); /* DL: call the list D_80102D38 */
#else
    GW(g++, 0xDE000000, D_102D38);
#endif
    *arg0 = g;
}
