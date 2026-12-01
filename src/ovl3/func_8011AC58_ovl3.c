#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

f32 sqrtf(f32);

/* moves arg0 towards arg1 by arg2 */
void func_8011AC58_ovl3(Vec *arg0, Vec *arg1, s32 arg2) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    dx = arg1->x - arg0->x;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    len = sqrtf(dx * dx + dy * dy + dz * dz);
    if (len != 0.0f) {
        if (len < arg2) {
            arg0->x = arg1->x;
            arg0->y = arg1->y;
            arg0->z = arg1->z;
        } else {
            arg0->x += dx * arg2 / len;
            arg0->y += dy * arg2 / len;
            arg0->z += dz * arg2 / len;
        }
    }
}
