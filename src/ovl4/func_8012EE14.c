#include "common.h"

typedef struct Vec3_8012EE14 { f32 x, y, z; } Vec3;

Vec3 *func_8012EE14(Vec3 *a, Vec3 *b, Vec3 *out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    return out;
}
