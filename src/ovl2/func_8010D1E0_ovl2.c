#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Cond;

typedef struct {
    u8 pad0[0x12];
    u8 unk12;
    u8 pad13[0x19];
    u16 unk2C;
    u8 pad2E[2];
    u16 unk30;
} S80097EC0;

extern S80097EC0 D_80097EC0;
extern u16 D_800BD900[];

s32 func_8010D1E0_ovl2(Cond *arg0) {
    s32 r = 0;
    u16 v;
    u16 id;

    if (arg0->unk0 & 8) {
        id = arg0->unk2;
        r = -(D_80097EC0.unk12 == id);
    } else {
        id = arg0->unk2;
        switch (id & 0xF000) {
        case 0x1000:
            v = D_80097EC0.unk30;
            break;
        case 0:
            v = D_80097EC0.unk2C;
            break;
        default:
            v = D_800BD900[((id & 0xF000) - 0x2000) >> 12];
            break;
        }
        if (v == (id & 0xFFF)) {
            r = -1;
        }
    }
    if ((r == 0 && (arg0->unk0 & 1)) || (r != 0 && !(arg0->unk0 & 1))) {
        return -1;
    }
    return 0;
}
