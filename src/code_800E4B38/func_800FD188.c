#include "common.h"

typedef struct W {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x10];
    f32 unk28[5];
    s16 unk3C;
    s16 unk3E;
    char pad40[0xC];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    char pad52[0xE];
    f32 unk60;
    char pad64[4];
    f32 unk68;
    char pad6C[0x14];
    u8 unk80;
    char pad81;
    u16 unk82;
    char pad84[0xC];
    f32 unk90;
    char pad94[0x16];
    s16 unkAA;
    char padAC[2];
    s16 unkAE;
    char padB0[4];
    s16 unkB4;
    char padB6[0x33];
    u8 unkE9;
    char padEA[4];
    u8 unkEE;
    char padEF[0x2C4 - 0xEF];
    f32 unk2C4[5];
    char pad2D8[0xC];
    u32 *unk2E4;
} W;
extern W *D_8015A6F0;
extern W *D_8016B8E8;
extern W *D_80159618;
extern u32 D_80097EC0;
extern u32 D_800A9950;
f32 func_800FD6DC(f32, f32);

void func_800FD188(void) {
    s32 i;
    s32 a;
    u16 g;
    W *p;
    u8 f;

    D_8015A6F0->unk3C = func_800FD6DC(D_8016B8E8->unkAA, 0.1f);
    D_8015A6F0->unk4C = func_800FD6DC(D_80159618->unkAA, 0.3f);
    i = 0;
    D_8015A6F0->unk3E = func_800FD6DC(D_8016B8E8->unkAE, 0.1f);
    D_8015A6F0->unk4E = func_800FD6DC(D_80159618->unkAE, 0.2f);
    D_8015A6F0->unk60 = func_800FD6DC(D_8015A6F0->unk68, 0.2f);
    D_8015A6F0->unk90 = func_800FD6DC(D_8015A6F0->unk90, 0.1f);
    do {
        D_8015A6F0->unk28[i] = func_800FD6DC(D_8016B8E8->unk2C4[i], 0.1f);
        i++;
    } while (i < 5);
    switch (D_80159618->unk14) {
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
        D_8015A6F0->unk50 = func_800FD6DC(D_80159618->unkB4, 0.3f);
        break;
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
        D_8015A6F0->unk50 = 0x3C;
        break;
    default:
        D_8015A6F0->unk50 = 0;
        break;
    }
    D_8015A6F0->unk82 &= 0x1E00;
    a = 0x100;
    if (D_8016B8E8->unk82 & 1) {
        g = D_80159618->unk82;
        if (g & 1) {
            a = 1;
        } else if (g & 0x400) {
            a = 0x2000;
        } else if (g & 2) {
            a = 2;
        } else {
            a = 4;
        }
    } else if (D_8016B8E8->unk82 & 2) {
        g = D_80159618->unk82;
        if (g & 1) {
            a = 8;
        } else if (g & 2) {
            a = 0x10;
        } else {
            a = 0x20;
        }
    } else if (D_8016B8E8->unk82 & 4) {
        g = D_80159618->unk82;
        if (g & 1) {
            a = 0x40;
        } else if (g & 2) {
            a = 0x80;
        }
    } else if (D_8016B8E8->unk82 & 0x400) {
        g = D_80159618->unk82;
        if (g & 1) {
            a = 0x4000;
        } else if (g & 0x400) {
            a = 0x8000;
        }
    }
    p = D_8015A6F0;
    p->unk80 &= 0xEF;
    p->unk82 |= a;
    f = 0;
    if (D_8016B8E8->unk2E4[0x34 / 4] & 0x2000) {
        f = (D_8016B8E8->unkEE << 2) & 0x10;
        if (D_80159618->unk2E4[0x34 / 4] & 0x2000) {
            f = 0x10;
        }
    }
    D_8015A6F0->unk80 = f | D_8015A6F0->unk80;
    D_8015A6F0->unk80 &= 0xDF;
    if ((D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40) && !(D_8016B8E8->unkE9 & 0x10)) {
        D_8015A6F0->unk80 |= 0x20;
    }
    D_8015A6F0->unk80 &= 0xBF;
    if ((D_80097EC0 & 0x4000) && (D_800A9950 & 0x400)) {
        D_8015A6F0->unk80 |= 0x40;
    }
}
