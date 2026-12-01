#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    u8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    u16 unk50;
    u8 pad52[0x5A - 0x52];
    u16 unk5A;
    u8 pad5C[0x60 - 0x5C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Row;

typedef struct {
    u8 pad0[8];
    u8 unk8[0x20];
} Unk80091CA0;

extern Part *D_80159D0C;
extern s16 D_80159CFC;
extern s16 D_80159D02;
extern Row D_8014FB4C[];
extern Unk80091CA0 D_80091CA0;
void func_80133FD8_ovl3(s32);
s32 func_80133988_ovl3(s32);
void func_80133478_ovl3(s32);
s32 func_80133ABC_ovl3(void);

void func_801340A0_ovl3(void) {
    Part *p = &D_80159D0C[D_80159CFC];
    s32 n;

    if (p->unk62 != 0) {
        n = D_8014FB4C[p->unk60 & 0xFF].unk4;
        D_80091CA0.unk8[n] = p->unk4E;
        func_80133FD8_ovl3(n);
        D_80159D02 = func_80133988_ovl3(0);
        p->unk62 = 1;
    }
    func_80133478_ovl3(0x15);
    func_80133ABC_ovl3();
}
