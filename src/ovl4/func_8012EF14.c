#include "common.h"

typedef struct Vec3_8012EF14 { f32 x, y, z; } Vec3;

void func_8012EDCC(Vec3 *);

f32 func_8012EF14(Vec3 *a, Vec3 *b) {
    Vec3 u = *a;
    Vec3 v = *b;

    func_8012EDCC(&u);
    func_8012EDCC(&v);
    return u.x * v.x + u.y * v.y + u.z * v.z;
}
