#include "common.h"

typedef struct Obj {
    f32 unk0;
    char pad4[4];
    f32 unk8;
} Obj;
typedef struct Obj2 {
    char pad0[0x60];
    s32 unk60;
    char pad64[0xBC];
    f32 unk120;
    char pad124[4];
    f32 unk128;
} Obj2;

void func_800EBBF4(Obj2 *obj, Obj *obj2) {
    obj2->unk0 = obj->unk120;
    obj2->unk8 = obj->unk128;
    switch (obj->unk60) {
    case 0:
        obj2->unk8 = 265.0f;
        break;
    case 1:
        obj2->unk0 = 265.0f;
        break;
    case 2:
        obj2->unk8 = -265.0f;
        break;
    case 3:
        obj2->unk0 = -265.0f;
        break;
    }
}
