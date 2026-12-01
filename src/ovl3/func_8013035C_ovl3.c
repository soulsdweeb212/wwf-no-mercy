#include "common.h"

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
    Res unk8[10];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    s16 unk114;
} Unk800A9478;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
} Unk800A10E4;

extern Unk800A84F0 D_800A84F0;
extern Unk800A9478 D_800A9478;
extern Unk800A10E4 D_800A10E4;

void func_8013035C_ovl3(void) {
    s32 i;
    Res *p;

    D_800A10E4.unk1C = D_800A9478.unk112;
    D_800A10E4.unk18 = D_800A9478.unk114;
    p = D_800A84F0.unk8;
    for (i = 0; i < 10; i++, p++) {
        p->unk2 = 0;
        p->unk6 = -1;
        p->unk7 = -1;
    }
}
