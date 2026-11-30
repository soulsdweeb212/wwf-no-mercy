#include "common.h"

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

void func_8011C524_ovl3(Vtx *v, s32 x0, s32 y0, s32 x1, s32 y1, s32 r, s32 g, s32 b, s32 a) {
    v[0].x = v[2].x = x0;
    v[1].x = v[3].x = x1;
    v[0].y = v[1].y = y0;
    v[2].y = v[3].y = y1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].r = v[1].r = r;
    v[0].g = v[1].g = g;
    v[0].b = v[1].b = b;
    v[2].r = v[3].r = 255;
    v[2].g = v[3].g = 255;
    v[2].b = v[3].b = 255;
    v[0].a = v[1].a = v[2].a = v[3].a = a;
}
