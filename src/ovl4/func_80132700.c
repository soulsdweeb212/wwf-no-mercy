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
#ifdef TARGET_PC
s32 func_8012EC28(Vec3 *);
#else
void func_8012EC28(Vec3 *);
#endif

#ifdef TARGET_PC
/* PC: the N64 function returns nothing, but func_8012EC28, its last call, leaves its result in v0, and callers read it
 * there: in the asm only the epilogue follows that jal. The PC returns it. port_decls.h declares the
 * vectors void *, because each caller has a type of its own for them. */
s32 func_80132700(void *arg0, s32 angle, void *arg2) {
    Vec3 *pos = arg0;
    Vec3 *out = arg2;
#else
void func_80132700(Vec3 *pos, s32 angle, Vec3 *out) {
#endif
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
#ifdef TARGET_PC
    return func_8012EC28(&v);
#else
    func_8012EC28(&v);
#endif
}
