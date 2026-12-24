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

typedef struct {
    s32 min;
    s32 max;
} Range;

extern Vtx *D_80158328;
u32 func_80034AE0(void *);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);

/* func_8011CA60_ovl3 - name: drawQuadInRanges(gfx, x, y, s0, t0, s1, t1)
 *
 * As func_8011C948_ovl3, with the corners given as two ranges (func_8011C004_ovl3).
 */
void func_8011CA60_ovl3(Gfx **arg0, Range *arg1, Range *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;

    GW(g++, 0x01004008, func_80034AE0(D_80158328));
    func_8011C004_ovl3(D_80158328++, arg1, arg2, arg3, arg4, arg5, arg6);
    GW(g++, 0x07000206, 0x604);
    D_80158328 += 3;
    *arg0 = g;
}
