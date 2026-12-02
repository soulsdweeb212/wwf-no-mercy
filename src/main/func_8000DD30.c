#include "common.h"

typedef struct Obj {
    char pad0[4];
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Obj;

void func_8000093C(void *);

void func_8000DD30(Obj *obj) {
    if (obj->unk4 != 0) {
        obj->unk4 = 0;
        if (obj->unk8 != 0) {
            func_8000093C(obj->unk8);
            obj->unk8 = 0;
        }
        if (obj->unkC != 0) {
            func_8000093C(obj->unkC);
            obj->unkC = 0;
        }
        if (obj->unk10 != 0) {
            func_8000093C(obj->unk10);
            obj->unk10 = 0;
        }
    }
}
