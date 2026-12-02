#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

void func_8012ECA0(Vec3 *a, Vec3 *b, Vec3 *c) {
    c->x = b->x - a->x;
    c->y = b->y - a->y;
    c->z = b->z - a->z;
}
