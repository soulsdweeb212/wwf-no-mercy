#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;
extern f64 D_80151280;
extern f64 D_80151288;
f32 func_80034EF0(f32);
f32 func_80036460(f32);
f32 func_8012E0F0(f32);
f32 func_8012E158(s32);
void func_8012EC28(Vec3 *);

void func_80132700(Vec3 *pos, s32 angle, Vec3 *out) {
    Vec3 v;
    f32 bound;
    f32 t;
    f32 z;

    switch (angle) {
        case 0:
            v.x = pos->x;
            v.z = 230.0f;
            break;
        case 0x400:
            v.x = 230.0f;
            v.z = pos->z;
            break;
        case -0x400:
            v.x = -230.0f;
            v.z = pos->z;
            break;
        case 0x800:
        case -0x800:
            v.x = pos->x;
            v.z = -230.0f;
            break;
        default:
            bound = -230.0f;
            if (angle > -0x400 && angle < 0x400) {
                bound = 230.0f;
            }
            t = func_8012E0F0(bound - pos->z);
            t = func_8012E0F0(t / func_80034EF0(func_8012E158(angle)));
            t = t * func_80036460(func_8012E158(angle)) + pos->x;
            if (t >= D_80151280 && t <= D_80151288) {
                v.x = t;
                v.z = bound;
            } else {
                bound = -230.0f;
                if (angle >= 0) {
                    bound = 230.0f;
                }
                t = func_8012E0F0(bound - pos->x);
                t = func_8012E0F0(t / func_80036460(func_8012E158(angle)));
                z = t * func_80034EF0(func_8012E158(angle)) + pos->z;
                v.x = bound;
                v.z = z;
            }
            break;
    }
    v.y = 90.0f;
    if (out != NULL) {
        *out = v;
    }
    func_8012EC28(&v);
}
