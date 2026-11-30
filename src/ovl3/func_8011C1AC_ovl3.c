#include "common.h"

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

void func_8011C1AC_ovl3(Vtx *v, s32 x, s32 y, s32 r, s32 g, s32 b) {
    v->x = x;
    v->y = y;
    v->z = 0;
    v->r = r;
    v->g = g;
    v->b = b;
    v->a = 255;
}
