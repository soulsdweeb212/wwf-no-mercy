#include "common.h"

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

void func_8011C1FC_ovl3(Vtx *v, s32 x0, s32 y0, s32 x1, s32 y1, s32 c, s32 a) {
    v[0].x = x0;
    v[1].x = x1;
    v[0].y = y0;
    v[1].y = y1;
    v[0].z = v[1].z = 0;
    v[0].r = v[0].g = v[0].b = v[1].r = v[1].g = v[1].b = c;
    v[0].a = v[1].a = a;
}
