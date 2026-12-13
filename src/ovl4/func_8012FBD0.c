#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Delta {
    Vec3 unk0;
    Vec3 unkC;
    Vec3 unk18;
} Delta;
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x76];
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    char pad8C[0x1A];
    s16 unkA6;
    char padA8[0x64];
    s32 unk10C;
    char pad110[0x4];
    Vec3 unk114[35];
    char pad2B8[0xA0];
} Man;                          /* 0x358 */

extern Man D_80159990[4];

f32 func_8012E0F0(f32);
s32 func_8012E294(s32, s32);
f32 func_8012EB34(Vec3 *, Vec3 *, Delta *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 */
s32 func_8012ED34(f32, f32);
#endif

s32 func_8012FBD0(s32 i, Vec3 *look) {
    Delta delta;
    Man *man;
    f32 diff;
    f32 step;

    man = &D_80159990[i];
    if (man->unk8A & 0x100) {
        func_8012EB34(&man->unk114[5], &D_80159990[man->unk8].unk114[5], &delta);
        diff = func_8012E294(delta.unk18.y, man->unk10C) * (360.0 / 4096);
        step = diff;
        if (step > 8.0) {
            step = 8.0f;
        }
        if (step < -8.0) {
            step = -8.0f;
        }
        look->y += step;
        if (func_8012E0F0(look->y) > func_8012E0F0(diff)) {
            look->y = diff;
        }
        if (look->y > 67.5) {
            look->y = 67.5f;
        }
        if (look->y < -67.5) {
            look->y = -67.5f;
        }
        if (!(man->unk82 & 0xA) && man->unkA6 != 0x2F3C) {
            look->y = 0.0f;
        }
        diff = -(func_8012E294(func_8012ED34(delta.unkC.y * 1.25, delta.unk0.y), 0x400) * (360.0 / 4096));
        step = diff;
        if (step > 4.0) {
            step = 4.0f;
        }
        if (step < -4.0) {
            step = -4.0f;
        }
        look->x += step;
        if (func_8012E0F0(look->x) > func_8012E0F0(diff)) {
            look->x = diff;
        }
        if (look->x > 30.0) {
            look->x = 30.0f;
        }
        if (look->x < -30.0) {
            look->x = -30.0f;
        }
        return 1;
    }
    look->x = 0.0f;
    look->y = 0.0f;
    look->z = 0.0f;
    return 0;
}
