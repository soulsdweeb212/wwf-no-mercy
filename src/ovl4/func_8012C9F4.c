#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man Man;
typedef struct Anim Anim;

u16 func_8012CB8C(Man *, Man *, Man *, f32, Anim *, Vec3 *, Vec3 *, u16, s32, s32);

u16 func_8012C9F4(Man *man, Man *partner, Man *third, f32 scale, Vec3 *point, s32 parts) {
    return func_8012CB8C(man, partner, third, scale, NULL, NULL, point, 0, parts, 1);
}
