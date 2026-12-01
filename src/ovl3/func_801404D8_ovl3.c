#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x60 - 0x4C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x14 - 6];
    Part *unk14;
    u8 pad18[0x138 - 0x18];
} Menu;

extern Menu D_8015A580;
extern u16 D_8010663E;
s32 func_80140400_ovl3(s32);

s32 func_801404D8_ovl3(void) {
    Part *p = D_8015A580.unk14;
    u16 v = p[1].unk62;

    if ((v >> 8) < 10U) {
        if (D_8010663E & 0x8000) {
            v = 0x900;
        }
        p[1].unk62 = func_80140400_ovl3(v);
    } else {
        D_8015A580.unk14[7].unk4A &= 0xFFF0;
        D_8015A580.unk14[6].unk4A &= 0xFFF0;
        D_8015A580.unk4 = 7;
    }
    return -1;
}
