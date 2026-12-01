#include "common.h"

typedef struct { f32 x, y, z; } Vec3;

void func_8012EE80(Vec3 *a, Vec3 *b, Vec3 *out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}
