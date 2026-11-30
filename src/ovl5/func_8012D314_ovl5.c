#include "common.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0x254];
    Vec unk254;
    u8 pad260[0xB8];
} Man;
typedef struct {
    u8 pad0[0x4BC];
    Man *unk4BC;
} Scene;
typedef struct { u16 unk0; u16 unk2; u8 pad4[0x4C]; } Unk801506C0;
extern Unk801506C0 D_801506C0;
extern Unk801506C0 D_80150710;

u8 func_8012D314_ovl5(Scene *arg0, s32 arg1) {
    Unk801506C0 *p;
    Vec *v;

    p = &D_80150710;
    if (arg1 < 3) {
        p = &D_801506C0;
    }
    if (p->unk2 & 0x800) {
        v = &arg0->unk4BC[1].unk254;
    } else {
        v = &arg0->unk4BC[0].unk254;
    }
    switch (arg1) {
    case 0:
    case 3:
        if (v->x >= 205.0f || v->z >= 205.0f) {
            return 1;
        }
        break;
    case 1:
    case 4:
        if (230.0f - v->x <= 70.0f) {
            return 1;
        }
        break;
    case 2:
        if (200.0f - v->z <= 0.0f) {
            return 1;
        }
        break;
    }
    return 0;
}
