#include "common.h"

typedef struct Obj {
    char pad0[0x1A];
    s8 unk1A;
} Obj;

void func_8000E768(Obj *obj, s32 arg1) {
    if ((arg1 & 0xFF) < 4U) {
        obj->unk1A = arg1 | 0x80;
    }
}
