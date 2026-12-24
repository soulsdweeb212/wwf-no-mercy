#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x108];
    s16 unk108;
} Game;

extern Vtx *D_80158328;
extern Game D_800A9478;

u32 func_80034AE0(Vtx *);
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_800DAC40_ovl1(s32, s32 *, s32 *);
void func_8011BF8C_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_8011E2B4_ovl3 - name: drawScrollBar(gfx, first, shown, total, x, y)
 *
 * Draws a scroll bar in the ranges x and y (inferred): its track, its thumb for `shown` of `total` lines from
 * `first`, and its two end arrows, from 16 vertices and picture 0x4592; the arrows only when there is more to see.
 * Nothing when total or shown is 0.
 */
void func_8011E2B4_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, s32 *arg5) {
    Gfx *g;
    s32 top;
    s32 bottom;
    s32 end;
    s32 h;
    s32 y0;
    s32 y1;

    g = *arg0;
    if (arg3 == 0 || arg2 == 0) {
        return;
    }
    if (func_800E06D8_ovl1(&g, 0x4592) == 0) {
        return;
    }
    if (arg5[1] - arg5[0] < arg4[1] - arg4[0]) {
        top = arg5[1];
        bottom = arg5[0];
    } else {
        top = arg5[0] + (arg4[1] - arg4[0]);
        bottom = arg5[1] - (arg4[1] - arg4[0]);
    }
    h = bottom - top;
    end = arg1 + arg2;
    y0 = top + h * arg1 / arg3;
    y1 = top + h * end / arg3;
    GW(g++, 0x01010020, func_80034AE0(D_80158328));
    func_8011BF8C_ovl3(D_80158328++, arg4[0], top, arg4[1], bottom, 0x20, 0, 0x2F, 0xF);
    D_80158328 += 3;
    func_8011BF8C_ovl3(D_80158328++, arg4[0], y0, arg4[1], y1, 0x10, 0, 0x1F, 0xF);
    D_80158328 += 3;
    func_800DAC40_ovl1(D_800A9478.unk108, arg4, arg5);
    func_8011BF8C_ovl3(D_80158328++, arg4[0], arg5[0], arg4[1], top, 0, 0, 0xF, 0xF);
    D_80158328 += 3;
    func_8011BF8C_ovl3(D_80158328++, arg4[0], bottom, arg4[1], arg5[1], 0x30, 0, 0x3F, 0xF);
    D_80158328 += 3;
    GW(g++, 0x07000206, 0x604);
    GW(g++, 0x07080A0E, 0x80E0C);
    if (arg1 != 0) {
        GW(g++, 0x07101216, 0x101614);
    }
    if (end < arg3) {
        GW(g++, 0x07181A1E, 0x181E1C);
    }
    *arg0 = g;
}
