#include "common.h"

typedef struct Obj {
    char pad0[0x3E];
    s16 unk3E;
    char pad40[0x5E];
    s16 unk9E;
    char padA0[4];
    s16 unkA4;
    char padA6[0x24E];
    u8 unk2F4;
    u8 unk2F5;
} Obj;

void func_8001A7B0(s16, s16, void *);

void func_80142AE4(Obj *obj, Obj *obj2) {
    if (obj->unk2F4 != 0 && obj->unkA4 == obj->unk2F5 + 7) {
        func_8001A7B0(obj2->unk9E, obj->unk3E, obj);
    }
}
