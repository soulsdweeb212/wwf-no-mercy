#include "common.h"

typedef struct Obj {
#ifdef TARGET_PC
    char pad0[0x3C];
    s32 unk3C; /* PC: the other files' 32-bit number, whose low half the N64 reads as unk3E */
#else
    char pad0[0x3E];
    s16 unk3E;
#endif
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
#ifdef TARGET_PC
        /* PC: the N64 reads the low half of the 32-bit number at +0x3C through a field at +0x3E. */
        func_8001A7B0(obj2->unk9E, (s16)obj->unk3C, obj);
#else
        func_8001A7B0(obj2->unk9E, obj->unk3E, obj);
#endif
    }
}
