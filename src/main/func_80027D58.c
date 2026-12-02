#include "common.h"

typedef struct Obj {
    char pad0[0x10];
    s32 unk10;
} Obj;

s32 func_80027D58(Obj *obj) {
    return obj->unk10;
}
