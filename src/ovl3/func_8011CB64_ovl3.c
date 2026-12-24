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
void func_8011C49C_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8011C524_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_8011CB64_ovl3 - name: drawShadedQuad(gfx, x0, y0, x1, y1, r, g, b, a, flip)
 *
 * Draws one untextured quadrangle with shaded vertex colours (func_8011C49C_ovl3, or func_8011C524_ovl3 when flip is
 * set), with the colour combiner set for shading and alpha a, and sets the combiner back for textures after it.
 */
void func_8011CB64_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    Gfx *g;

    g = *arg0;
    GW(g++, 0xFC51FEA3, 0x44FE773B);
    GW(g++, 0xE200001C, 0x504240);
    GW(g++, 0xFA000000, arg8 & 0xFF);
    GW(g++, 0x01004008, func_80034AE0(D_80158328));
    if (arg9 != 0) {
        func_8011C524_ovl3(D_80158328++, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
        D_80158328 += 3;
    } else {
        func_8011C49C_ovl3(D_80158328++, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
        D_80158328 += 3;
    }
    GW(g++, 0x07000206, 0x604);
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    *arg0 = g;
}
