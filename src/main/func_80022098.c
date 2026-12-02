#include "common.h"

typedef struct Obj {
    char pad0[0xC];
    s32 unkC;
    s32 unk10;
} Obj;

void func_8000093C(void *);

void func_80022098(Obj *obj) {
    func_8000093C(obj->unkC);
    obj->unkC = 0;
    func_8000093C(obj->unk10);
    obj->unk10 = 0;
}
