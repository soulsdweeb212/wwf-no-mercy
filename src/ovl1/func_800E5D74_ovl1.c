#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f64 D_80103300;

void func_800E5D74_ovl1(Vec3f *arg0, s32 arg1) {
    arg0->y = 0.0f;
    if (arg0->x > -300.0f && arg0->x < 300.0f && arg0->z > -300.0f && arg0->z < 300.0f) {
        arg0->y = 90.0f;
    } else if (arg1 & 0x4000) {
        if (arg0->z >= 1800.0f) {
            arg0->y = 200.0f;
        } else if (arg0->x > -160.0f && arg0->x < 160.0f && arg0->z > 550.0f && arg0->z < 1800.0f) {
            arg0->y = (arg0->z - 550.0f) * D_80103300;
        }
    } else if (arg1 & 0x2000) {
        if (arg0->x > -160.0f && arg0->x < 160.0f && arg0->z >= 300.0f && arg0->z < 1800.0f) {
            arg0->y = 90.0f;
        }
    }
}
