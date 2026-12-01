#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[0x13];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s32 unk10;
    Part *unk14;
} Menu;

typedef struct {
    u8 pad0[0x1290];
    u8 unk1290;
} S800A4480;

typedef struct {
    u8 pad0[0xD1];
    u8 unkD1;
} S800BD4D0;

extern S800BD4D0 D_800BD4D0;
extern Menu D_801595A8;
extern S800A4480 D_800A4480;
extern u8 D_8015819D;

void func_8013913C_ovl3(s32 arg0) {
    Menu *m = &D_801595A8;
    Part *p = &m->unk14[6];

    if (arg0 >= D_8015819D) {
        D_800A4480.unk1290 = D_8015819D;
    } else {
        D_800A4480.unk1290 = arg0;
    }
    if (m->unkA == 2) {
        D_800BD4D0.unkD1 = D_800A4480.unk1290;
    } else {
        D_800BD4D0.unkD1 = 0;
    }
    p->unk60 = 0x6900;
}
