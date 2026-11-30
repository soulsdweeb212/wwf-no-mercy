#include "common.h"

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

typedef struct {
    s32 min, max;
} Range;

void func_8011C3D8_ovl3(Vtx *v, Range *x, Range *y, s32 s0, s32 t0, s32 s1, s32 t1) {
    v[0].x = v[2].x = x->min;
    v[1].x = v[3].x = x->max;
    v[0].y = v[1].y = y->min;
    v[2].y = v[3].y = y->max;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].s = v[2].s = s0 << 5;
    v[1].s = v[3].s = s1 << 5;
    v[0].t = v[1].t = t0 << 5;
    v[2].t = v[3].t = t1 << 5;
    v[0].r = v[0].g = v[0].b = v[3].r = v[3].g = v[3].b = 255;
    v[1].r = v[1].g = v[1].b = v[2].r = v[2].g = v[2].b = 0;
    v[0].a = v[1].a = v[2].a = v[3].a = 255;
}
