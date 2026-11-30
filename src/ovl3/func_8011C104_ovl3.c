#include "common.h"

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

void func_8011C104_ovl3(Vtx *v, s32 x, s32 y, s32 c) {
    v->x = x;
    v->y = y;
    v->z = 0;
    v->r = c;
    v->g = c;
    v->b = c;
    v->a = 255;
}
