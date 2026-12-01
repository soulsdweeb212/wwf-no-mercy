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
    s8 unk1290;
} S800A4480;

s32 func_801390AC_ovl3(void);
s32 func_801390FC_ovl3(s32);
void func_8013913C_ovl3(s32);
extern Menu D_801595A8;
extern S800A4480 D_800A4480;

s32 func_801391B0_ovl3(s32 arg0) {
    Part *p = &D_801595A8.unk14[6];

    p->unk62 = func_801390AC_ovl3();
    if (arg0 == -1) {
        arg0 = D_800A4480.unk1290;
    } else if (arg0 == -2) {
        arg0 = func_801390FC_ovl3(p->unk62);
    }
    D_800A4480.unk1290 = arg0;
    func_8013913C_ovl3(arg0);
    return arg0;
}
