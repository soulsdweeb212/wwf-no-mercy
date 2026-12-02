#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

f32 func_8012ECD4();

void func_8012EDCC(Vec3 *a) {
    f32 length;

    length = func_8012ECD4();
    a->x /= length;
    a->y /= length;
    a->z /= length;
}
