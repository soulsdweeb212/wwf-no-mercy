#include "common.h"

typedef struct Vec3f { f32 x, y, z; } Vec3f;
typedef struct Ent {
    char pad0[0x54];
    Vec3f unk54;
    char pad60[0xAC4];
} Ent;                                  /* 0xB24 */

extern Ent D_800A11AC[];

void func_800E5D74_ovl1(Vec3f *, s32);

void func_800E6020_ovl1(s32 arg0, Vec3f *pos, s32 dir) {
    Ent *ent;

    ent = &D_800A11AC[arg0];
    pos->x = ent->unk54.x;
    pos->z = ent->unk54.z;
    if (dir > 0) {
        func_800E5D74_ovl1(pos, 0);
        return;
    }
    if (dir < 0) {
        pos->y = 90.0f;
    }
}
