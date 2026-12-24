#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

extern Vtx *D_80158328;
u32 func_80034AE0(void *);
void func_8011BF8C_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_8011C948_ovl3 - name: drawQuad(gfx, x0, y0, x1, y1, s0, t0, s1, t1)
 *
 * Draws one quadrangle from (x0, y0) to (x1, y1) with texture coordinates (s0, t0) to (s1, t1), from four vertices of
 * the vertex buffer (func_8011BF8C_ovl3).
 */
void func_8011C948_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    Gfx *g = *arg0;

    GW(g++, 0x01004008, func_80034AE0(D_80158328));
    func_8011BF8C_ovl3(D_80158328++, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    GW(g++, 0x07000206, 0x604);
    D_80158328 += 3;
    *arg0 = g;
}
