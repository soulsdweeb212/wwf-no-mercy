#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))
#define MODVTX(pkt, vtx, where, val) { Gfx *_g = (Gfx *)(pkt); _g->w0 = SHL(0x02, 24, 8) | SHL(where, 16, 8) | SHL((vtx) * 2, 0, 16); _g->w1 = (u32)(val); }
#define TRI(v0, v1, v2) (SHL((v0) * 2, 16, 8) | SHL((v1) * 2, 8, 8) | SHL((v2) * 2, 0, 8))
#define QUAD(pkt, v0, v1, v2, v3) { Gfx *_g = (Gfx *)(pkt); _g->w0 = SHL(0x07, 24, 8) | TRI(v0, v1, v2); _g->w1 = TRI(v0, v2, v3); }

/* func_800DB0D0_ovl1 - name: gfxSetQuad(gfx, first, x0, y0, x1, y1, s0, t0, s1, t1)
 *
 * Moves the four vertices from first on (G_MODIFYVTX) to the corners x0, y0 to x1, y1 (screen units, 4 a pixel) with
 * the texture coordinates s0, t0 to s1, t1, and draws them as one quad.
 */
void func_800DB0D0_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    Gfx *g = *arg0;

    MODVTX(g++, arg1, 0x18, VXY(arg2, arg3));
    MODVTX(g++, arg1 + 1, 0x18, VXY(arg4, arg3));
    MODVTX(g++, arg1 + 2, 0x18, VXY(arg2, arg5));
    MODVTX(g++, arg1 + 3, 0x18, VXY(arg4, arg5));
    MODVTX(g++, arg1, 0x14, VST(arg6, arg7));
    MODVTX(g++, arg1 + 1, 0x14, VST(arg8, arg7));
    MODVTX(g++, arg1 + 2, 0x14, VST(arg6, arg9));
    MODVTX(g++, arg1 + 3, 0x14, VST(arg8, arg9));
    QUAD(g++, arg1, arg1 + 1, arg1 + 3, arg1 + 2);
    *arg0 = g;
}
