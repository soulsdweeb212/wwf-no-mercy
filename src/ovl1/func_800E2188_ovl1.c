#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

s32 func_800DF040_ovl1(s32, s32);

/* Turns arg0 (pitch, yaw, roll in degrees) to look from arg2 to arg1, at most 3 degrees away from it. */
void func_800E2188_ovl1(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
    f32 x = arg1->x - arg2->x;
    f32 y = arg1->y - arg2->y;
    f32 z = arg1->z - arg2->z;
    f32 yaw;
    f32 pitch;

    pitch = func_800DF040_ovl1(y, sqrtf(x * x + z * z)) * -0.087890625;
    yaw = func_800DF040_ovl1(x, z) * 0.087890625;
    x = arg0->x - pitch;
    y = arg0->y - yaw;
    if (x < -180.0f) {
        x += 360.0f;
    }
    if (x > 180.0f) {
        x -= 360.0f;
    }
    if (y < -180.0f) {
        y += 360.0f;
    }
    if (y > 180.0f) {
        y -= 360.0f;
    }
    if (x < -3.0f) {
        arg0->x = pitch - 3.0f;
    }
    if (x > 3.0f) {
        arg0->x = pitch + 3.0f;
    }
    if (y < -3.0f) {
        arg0->y = yaw - 3.0f;
    }
    if (y > 3.0f) {
        arg0->y = yaw + 3.0f;
    }
    arg0->z = 0;
}
