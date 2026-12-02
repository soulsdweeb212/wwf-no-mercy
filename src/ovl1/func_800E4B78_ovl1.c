#include "common.h"

typedef struct Obj {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Obj;

s32 func_800E4B78_ovl1(Obj *obj) {
    return ((obj->unk0 << 0x18) + (obj->unk1 << 0x10) + (obj->unk2 << 8)) | obj->unk3;
}
