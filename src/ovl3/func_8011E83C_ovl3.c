#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    Range y;
    Range x;
} Box;

extern Vtx *D_80158328;
extern u8 D_8014FCC8[];
#ifndef TARGET_PC /* on PC, the vertices' address goes into the command whole (port_dl_write_addr) */
u32 func_80034AE0(void *);
#endif
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011BF68_ovl3, with its definition's s16 x and y */
void func_8011BF68_ovl3(Vtx *, s32, s32, s32, s32);
#endif

/* func_8011E83C_ovl3 - name: setFrameVertices(gfx, box, frame)
 *
 * Grows the box by 4 on each side and by func_800DAC40_ovl1's steps at frame, and writes a G_VTX of 16 vertices: a
 * 4 by 4 grid whose inner lines lie 12 pixels inside the edges, with texture coordinates from D_8014FCC8 (a frame
 * drawn in nine pieces).
 *
 * Terms:
 *   box   two ranges, y first, then x.
 */
void func_8011E83C_ovl3(Gfx **arg0, Box *arg1, s32 arg2) {
    s32 pos[2][4];
    Gfx *g;
    s32 i;
    s32 j;

    g = *arg0;
    arg1->y.min -= 4;
    arg1->y.max += 4;
    arg1->x.min -= 4;
    arg1->x.max += 4;
    func_800DAC40_ovl1(arg2, &arg1->x, &arg1->y);
    pos[0][0] = arg1->x.min;
    pos[0][1] = arg1->x.min + 12;
    pos[0][2] = arg1->x.max - 12;
    pos[0][3] = arg1->x.max;
    pos[1][0] = arg1->y.min;
    pos[1][1] = arg1->y.min + 12;
    pos[1][2] = arg1->y.max - 12;
    pos[1][3] = arg1->y.max;
#ifdef TARGET_PC
    /* PC: the vertices' address through port.h's port_dl_write_addr; the N64 writes the physical address (func_80034AE0). */
    port_dl_write_addr(g++, 0x01010020, D_80158328); /* VTX: 16 vertices at D_80158328 into slots 0 to 15 */
#else
    GW(g++, 0x01010020, func_80034AE0(D_80158328));
#endif
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            func_8011BF68_ovl3(D_80158328++, pos[0][j], pos[1][i], D_8014FCC8[j], D_8014FCC8[i]);
        }
    }
    *arg0 = g;
}
