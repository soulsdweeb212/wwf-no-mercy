#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Row;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s8 unk4;
    u8 unk5;
    s8 unk6;
    s8 unk7;
} Res;

typedef struct {
    u8 pad0[8];
    Res unk8[16];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Unk800A9478;

extern Unk800A84F0 D_800A84F0;
extern Unk800A9478 D_800A9478;
Row *func_80130004_ovl3(s32, s32);

void func_80130028_ovl3(void) {
    Res *p = D_800A84F0.unk8;
    s32 i;

    for (i = 0; i < D_800A9478.unk112 - 1; i++, p++) {
        p->unk2 = 0;
        p->unk6 = func_80130004_ovl3(D_800A9478.unk112, i)->unk0;
        p->unk7 = func_80130004_ovl3(D_800A9478.unk112, i)->unk1;
    }
    for (; i < 0x10; i++, p++) {
        p->unk2 = 0;
        p->unk6 = p->unk7 = -1;
    }
}
