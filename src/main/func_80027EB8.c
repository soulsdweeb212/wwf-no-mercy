#include "common.h"

typedef struct Obj {
    u8 unk0;
    char pad1[3];
    s32 unk4;
} Obj;

void func_80029C70(s32, s32, s32);
s32 func_8002AE10(s32);

void func_80027EB8(Obj *obj) {
    switch (obj->unk0) {
    case 0:
        func_80029C70(obj->unk4, -2, 1);
        break;
    case 1:
        func_80029C70(obj->unk4, -2, 0);
        break;
    case 2:
        func_8002AE10(obj->unk4);
        break;
    }
}
