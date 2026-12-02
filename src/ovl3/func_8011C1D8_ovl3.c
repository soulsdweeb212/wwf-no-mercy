#include "common.h"

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    char pad6[6];
    s8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
} Obj;

void func_8011C1D8_ovl3(Obj *obj, s16 arg1, s16 arg2, s8 arg3, s32 arg4) {
    obj->unk0 = arg1;
    obj->unk2 = arg2;
    obj->unk4 = 0;
    obj->unkE = arg3;
    obj->unkD = arg3;
    obj->unkC = arg3;
    obj->unkF = arg4;
}
