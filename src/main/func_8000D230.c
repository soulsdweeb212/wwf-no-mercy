#include "common.h"

typedef struct Obj {
    char pad0[0x20];
    s32 unk20;
} Obj;

void func_80010170(void *);

void func_8000D230(Obj *obj) {
    func_80010170(obj->unk20);
}
