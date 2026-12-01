#include "common.h"

typedef struct { s16 x, y, z; } Vec3s;
typedef struct { f32 x, y, z; } Vec3;

Vec3 *func_8012EC5C(Vec3s *in, Vec3 *out) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    return out;
}
