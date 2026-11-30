#include "common.h"

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

void func_8011BF8C_ovl3(Vtx *v, s32 x0, s32 y0, s32 x1, s32 y1, s32 s0, s32 t0, s32 s1, s32 t1) {
    v[0].x = v[2].x = x0;
    v[1].x = v[3].x = x1;
    v[0].y = v[1].y = y0;
    v[2].y = v[3].y = y1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].s = v[2].s = s0 << 5;
    v[1].s = v[3].s = s1 << 5;
    v[0].t = v[1].t = t0 << 5;
    v[2].t = v[3].t = t1 << 5;
}
