#include "common.h"

typedef struct Mtx {
    char pad0[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Mtx;

void func_80010FC4(Mtx *obj, s32 arg1, s32 arg2, s32 arg3) {
    obj->unk30 = arg1;
    obj->unk34 = arg2;
    obj->unk38 = arg3;
}
