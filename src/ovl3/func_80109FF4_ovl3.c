#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 pad4[8];
} Rec;

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
} Res;

typedef struct {
    u8 pad0[0x28];
    s16 unk28;
} S800A875C;

typedef struct {
    u8 pad0[0x5C];
    Rec unk5C[1];
} S800A8458;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

s32 func_80109EF8_ovl3(s32);
extern S800A875C D_800A875C;
extern S800A8458 D_800A8458;
extern S800A10E4 D_800A10E4;
void func_80109FF4_ovl3(Res *arg0, s32 arg1) {
    Rec *p = &D_800A8458.unk5C[D_800A875C.unk28];

    arg0->unk2 = arg1;
    arg0->unk0 = p->unk0;
    arg0->unk1 = p->unk2;
    arg0->unk4 = func_80109EF8_ovl3(D_800A10E4.unk8) + 0xF0;
}
