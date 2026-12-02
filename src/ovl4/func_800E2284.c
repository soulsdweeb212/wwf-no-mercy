#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;

extern Vec3 D_80158FF4;                 /* camera eye */
extern Vec3 D_80159000;

void func_800E2284(Vec3 *v) {
    D_80158FF4.x = v[0].x;
    D_80158FF4.y = v[0].y;
    D_80158FF4.z = -v[0].z;
    D_80159000.x = v[1].x;
    D_80159000.y = v[1].y;
    D_80159000.z = -v[1].z;
}
