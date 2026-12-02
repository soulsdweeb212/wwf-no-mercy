#include "common.h"

typedef struct Obj {
    char pad0[4];
    s16 unk4;
} Obj;

void func_800015A4(Obj *obj, s16 arg1) {
    obj->unk4 = arg1;
}
