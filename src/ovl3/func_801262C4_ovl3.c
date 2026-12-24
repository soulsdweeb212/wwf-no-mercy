#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx;

extern Vtx *D_80158328;

u32 func_80034AE0(void *);
void func_8011C2CC_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);

#define gSPVertex(pkt, v, n, v0) \
{ \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = 0x01000000 | ((n) << 12) | (((v0) + (n)) * 2); \
    _g->w1 = (u32)(v); \
}
#define gSP1Quadrangle(pkt, v0, v1, v2, v3, flag) \
{ \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = 0x07000000 | ((v0) * 2 << 16) | ((v1) * 2 << 8) | ((v2) * 2); \
    _g->w1 = ((v0) * 2 << 16) | ((v2) * 2 << 8) | ((v3) * 2); \
}

/* func_801262C4_ovl3 - name: drawBracketLine(gfx, x0, y0, x1, y1)
 *
 * Draws a line of the bracket (inferred) from (x0, y0) to (x1, y1) as two quads of six vertices
 * (func_8011C2CC_ovl3), shortened by 0x30 at each end.
 *
 * Worth knowing:
 *   - No C file calls it (inferred).
 */
void func_801262C4_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Gfx *g;

    g = *arg0;
#ifdef TARGET_PC
    /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical address that
     * func_80034AE0 (osVirtualToPhysical) gives; 0x0100600C is the first word that gSPVertex builds. */
    port_dl_write_addr(g++, 0x0100600C, D_80158328); /* VTX: 6 vertices, slots 0 to 5 */
#else
    gSPVertex(g++, func_80034AE0(D_80158328), 6, 0);
#endif
    if (arg1 < arg3) {
        func_8011C2CC_ovl3(D_80158328++, arg1 + 0x30, arg2, arg3 - 0x30, arg4, 0xC0, 0xFF, 0x40, 0xFF);
        D_80158328 += 5;
    } else {
        func_8011C2CC_ovl3(D_80158328++, arg3 + 0x30, arg4, arg1 - 0x30, arg2, 0xC0, 0xFF, 0x40, 0xFF);
        D_80158328 += 5;
    }
    gSP1Quadrangle(g++, 0, 1, 3, 2, 0);
    gSP1Quadrangle(g++, 2, 3, 5, 4, 0);
    *arg0 = g;
}
