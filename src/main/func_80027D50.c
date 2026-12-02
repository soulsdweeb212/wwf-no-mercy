#include "common.h"

typedef struct Obj {
    char pad0[0x10];
    s32 unk10;
} Obj;

/* identical to func_8000D3F0 (matched), with its names changed by decompdecomp */
void func_80027D50(Obj *obj, s32 arg1) {
    obj->unk10 = arg1;
}
