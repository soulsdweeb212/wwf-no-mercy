#include "common.h"

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s32 unk10;
} Obj;

void func_800329F0(Obj *obj, s32 arg1, s32 arg2, s32 arg3) {
    obj->unk0 = 0;
    obj->unk4 = arg1;
    obj->unk8 = arg2;
    obj->unkC = 0;
    obj->unkE = 0;
    obj->unk10 = arg3;
}
