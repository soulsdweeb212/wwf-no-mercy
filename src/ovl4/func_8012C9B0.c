#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Anim { char pad0[0x12]; } Anim;
typedef struct Man {
    char pad0[0x2E8];
    Anim unk2E8;
} Man;

u16 func_8012CB8C(Man *, Man *, Man *, f32, Anim *, Vec3 *, Vec3 *, u16, s32, s32);

u16 func_8012C9B0(Man *man, Man *partner, Man *third, f32 scale, u16 dirs, s32 parts) {
    return func_8012CB8C(man, partner, third, scale, &man->unk2E8, NULL, NULL, dirs, parts, 1);
}
