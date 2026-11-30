#include "common.h"

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

void func_8011C2CC_ovl3(Vtx *v, s32 x0, s32 y0, s32 x1, s32 y1, s32 c0, s32 a0, s32 c1, s32 a1) {
    v[0].x = v[2].x = v[4].x = x0;
    v[1].x = v[3].x = v[5].x = x1;
    v[0].y = y0 - 3;
    v[1].y = y1 - 3;
    v[2].y = y0;
    v[3].y = y1;
    v[4].y = y0 + 3;
    v[5].y = y1 + 3;
    v[0].z = v[1].z = v[2].z = v[3].z = v[4].z = v[5].z = 0;
    v[2].r = v[2].g = v[2].b = v[3].r = v[3].g = v[3].b = c0;
    v[0].r = v[0].g = v[0].b = v[1].r = v[1].g = v[1].b = v[4].r = v[4].g = v[4].b = v[5].r = v[5].g = v[5].b = c1;
    v[2].a = v[3].a = a0;
    v[0].a = v[1].a = v[4].a = v[5].a = a1;
}
