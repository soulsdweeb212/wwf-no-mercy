#include "common.h"

typedef struct S80097EC0 {
    char pad0[0x11];
    u8 unk11;
    char pad12[0x1E];
    u16 unk30;
    s16 unk32;
    u16 unk34;
    char pad36[8];
    u8 unk3E;
    s8 unk3F;
    u8 unk40;
} S80097EC0;

extern S80097EC0 D_80097EC0;

void func_800EBE0C_ovl1(s32 arg0, s32 arg1) {
    u8 old;

    if ((arg0 & 0xFFF) != D_80097EC0.unk30) {
        D_80097EC0.unk34 = D_80097EC0.unk30;
        D_80097EC0.unk30 = arg0 & 0xFFF;
        old = D_80097EC0.unk3E;
        D_80097EC0.unk3E = (arg0 >> 0xC) & 3;
        D_80097EC0.unk40 = old;
        if (((D_80097EC0.unk11 == 1) | (D_80097EC0.unk11 == 6)) != 0) {
            D_80097EC0.unk32 = arg1 & 0xFFF;
            D_80097EC0.unk3F = (arg1 >> 0xC) & 3;
        }
    }
}
