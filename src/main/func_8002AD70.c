#include "common.h"

typedef struct Obj {
    char pad0[0x1C];
    s8 unk1C;
    char pad1D[3];
    void *unk20;
} Obj;

extern s32 D_80052F98;

void func_8002AD70(Obj *obj) {
    obj->unk1C = 6;
    obj->unk20 = &D_80052F98;
}
