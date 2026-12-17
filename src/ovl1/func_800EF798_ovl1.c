#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

#ifndef TARGET_PC /* on PC, port_decls.h declares the display lists D_80102E40 and D_80102ED0 (overlay 1's data) */
extern u8 D_102E40[];
extern u8 D_102ED0[];
#endif

/* func_800EF798_ovl1 - name: drawBoxFrame(gfx, x, y, w, h, grow)
 *
 * Draws a box from (x, y), w by h, through the display lists D_102E40 and D_102ED0 with sixteen vertices moved by
 * gSPModifyVertex (02180000: XYSCREEN); while grow is below 8 the box grows from its middle and its border is grow
 * wide.
 */
void func_800EF798_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Gfx *g = *arg0;
    s32 n;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 m;
    s32 cy;

    n = 8;
    if (arg5 < 8) {
        n = arg5;
    }
    if (n >= 8) {
        x0 = arg1;
        y0 = arg2;
        x1 = x0 + arg3;
        y1 = y0 + arg4;
    } else {
        m = arg1 + arg3 / 2;
        x0 = m - arg3 * n / 16;
        x1 = m + arg3 * n / 16;
        cy = arg2 + arg4 / 2;
        y0 = cy - arg4 * n / 16;
        y1 = cy + arg4 * n / 16;
    }
#ifdef TARGET_PC
    /* PC: the display list's address goes through DL_ADDR. */
    port_dl_write_addr(g++, 0xDE000000, D_80102E40); /* DL: call the list D_80102E40 */
#else
    GW(g++, 0xDE000000, D_102E40);
#endif
    GW(g++, 0x02180000, VXY(x0, y0));
    GW(g++, 0x02180002, VXY(x1, y0));
    GW(g++, 0x02180004, VXY(x0, y1));
    GW(g++, 0x02180006, VXY(x1, y1));
    GW(g++, 0x02180008, VXY(x0, y0 - n));
    GW(g++, 0x0218000A, VXY(x1, y0 - n));
    GW(g++, 0x0218000C, VXY(x0, y1 + n));
    GW(g++, 0x0218000E, VXY(x1, y1 + n));
    GW(g++, 0x02180010, VXY(x0 - n, y0));
    GW(g++, 0x02180012, VXY(x1 + n, y0));
    GW(g++, 0x02180014, VXY(x0 - n, y1));
    GW(g++, 0x02180016, VXY(x1 + n, y1));
    GW(g++, 0x02180018, VXY((x0 + x1) / 2 - n, y1));
    GW(g++, 0x0218001A, VXY((x0 + x1) / 2 + n, y1));
    GW(g++, 0x0218001C, VXY((x0 + x1) / 2, y1 + n * 2));
#ifdef TARGET_PC
    /* PC: as above. */
    port_dl_write_addr(g++, 0xDE000000, D_80102ED0); /* DL: call the list D_80102ED0 */
#else
    GW(g++, 0xDE000000, D_102ED0);
#endif
    *arg0 = g;
}
