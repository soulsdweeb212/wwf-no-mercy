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
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
} Unk800A945C;

extern Part *D_8015982C;
extern Part *D_80159A9C;
extern Unk800A945C D_800A945C;
void func_80003714(s32);
void func_800E2CAC_ovl1(void);

void func_80132D88_ovl3(void) {
    Part *p = D_8015982C;
    s32 r;

    D_800A945C.unkC = p[0].unk4E;
    D_800A945C.unkD = p[1].unk4E;
    D_800A945C.unkE = p[3].unk4E;
    p = D_80159A9C;
    D_800A945C.unk10 = p[0].unk4E;
    D_800A945C.unk11 = p[1].unk4E;
    D_800A945C.unk12 = p[2].unk4E;
    if (D_800A945C.unk10 == 0) {
        func_80003714(1);
    } else {
        func_80003714(0);
    }
    func_800E2CAC_ovl1();
}
