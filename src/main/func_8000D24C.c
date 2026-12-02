#include "common.h"

typedef struct Obj {
    s32 unk0;
    char pad4[0x28];
    s16 unk2C;
    s16 unk2E;
    s32 unk30;
} Obj;

void func_8000D24C(Obj *obj, s32 arg1, s16 arg2, s16 arg3) {
    obj->unk2C = arg2;
    obj->unk0 = 1;
    obj->unk2E = arg3;
    if ((arg2 << 0x10) != 0) {
        obj->unk30 = arg1 + ((arg3 << 0x10) >> 0xC);
        return;
    }
    obj->unk30 = 0;
}
