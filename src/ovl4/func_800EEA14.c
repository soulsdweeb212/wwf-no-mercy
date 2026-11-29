#include "common.h"

typedef struct Obj {
    u8 pad0[0x60];
    s32 unk60;
    u8 pad64[0xAE - 0x64];
    u16 unkAE;
    u8 padB0[0xEE - 0xB0];
    u8 unkEE;
    u8 padEF[0x288 - 0xEF];
    f32 x;
    f32 y;
    f32 z;
    u8 pad294[0x2CC - 0x294];
    f32 unk2CC;
    f32 unk2D0;
} Obj;
extern f32 D_801451D0[];
extern f32 D_801451D8[];
extern f32 D_801451E0[];
extern f32 D_801451E8[];
extern f64 D_8014E990, D_8014E998, D_8014E9A0, D_8014E9A8;

s32 func_800EEA14(Obj *obj, s32 type) {
    s32 idx;
    s32 lvl;
    s32 flag;
    f32 f;
    f32 scale;

    obj->x = 0.0f;
    obj->z = 0.0f;
    obj->y = 0.0f;
    flag = obj->unkEE & 4;
    idx = flag != 0;
    switch (type) {
    case 0:
        f = D_801451D0[idx];
        obj->y = f;
        if (!(obj->unkEE & 4)) {
            lvl = (s16)((s16)obj->unkAE / 20);
            if (lvl > 4) {
                lvl = 4;
            }
            obj->y = f - (4 - lvl) * D_8014E990;
        }
        break;
    case 1:
        obj->y = D_801451E0[idx];
        break;
    case 2:
        switch (obj->unk60) {
        case 0:
            obj->x = D_801451D8[idx];
            break;
        case 1:
            obj->z = -D_801451D8[idx];
            break;
        case 2:
            obj->x = -D_801451E8[idx];
            break;
        case 3:
            obj->z = D_801451D8[idx];
            break;
        }
        break;
    case 3:
        switch (obj->unk60) {
        case 0:
            obj->x = -D_801451E8[idx];
            break;
        case 1:
            obj->z = D_801451E8[idx];
            break;
        case 2:
            obj->x = D_801451D8[idx];
            break;
        case 3:
            obj->z = -D_801451E8[idx];
            break;
        }
        break;
    }
    if (obj->unkEE & 4) {
        return type + 0x320E;
    }
    scale = ((obj->unk2CC + obj->unk2D0) * D_8014E998 + D_8014E9A0) * D_8014E9A8;
    obj->x *= scale;
    obj->z *= scale;
    obj->y *= scale;
    if (type == 0) {
        return lvl + 0x3212;
    }
    return type + 0x3207;
}
