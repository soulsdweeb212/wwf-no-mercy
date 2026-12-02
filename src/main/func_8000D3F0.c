#include "common.h"

typedef struct Obj {
    char pad0[0x10];
    s32 unk10;
} Obj;

void func_8000D3F0(Obj *obj, s32 arg1) {
    obj->unk10 = arg1;
}
