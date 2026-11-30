#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
} Src;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} Dst;

Src *func_8010EF5C_ovl2(s32, s32);

s32 func_8010EFC4_ovl2(s32 arg0, s32 arg1, Dst *arg2) {
    Src *p = func_8010EF5C_ovl2(arg0, arg1);

    arg2->unk0 = p->unk0;
    arg2->unk8 = p->unk2;
    if (p->unk4 & 0x10) {
        arg2->unk4 = -400.0f;
    } else {
        arg2->unk4 = 0.0f;
    }
    arg2->unk10 = p->unk4 & 0xFC0;
    return (p->unk4 & 0xF) * 4;
}
