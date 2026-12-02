#include "common.h"

typedef struct Obj {
    char pad0[4];
    s32 unk4;
} Obj;

s32 func_80027D24(Obj *obj) {
    return obj->unk4;
}
