#include "common.h"

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Obj;

void func_8000E6C0(Obj *obj, s32 arg1, s32 arg2, s32 arg3) {
    obj->unk0 = arg1;
    obj->unk4 = arg2;
    obj->unk8 = arg3;
}
