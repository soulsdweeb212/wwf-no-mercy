#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man Man;
typedef struct Anim Anim;

u16 func_8012CB8C(Man *, Man *, Man *, f32, Anim *, Vec3 *, Vec3 *, u16, s32, s32);

u16 func_8012C974(Man *man, Man *partner, Man *third, f32 scale, s32 parts) {
    return func_8012CB8C(man, partner, third, scale, NULL, NULL, NULL, 0, parts, 1);
}
