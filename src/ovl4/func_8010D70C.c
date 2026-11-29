#include "common.h"

typedef struct C {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[6];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    char pad24[0x18];
    s16 unk3C;
    char pad3E[0xA];
    s32 unk48;
    s16 unk4C;
} C;
typedef struct D {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x66];
    u16 unk82;
    char pad84[0x65];
    u8 unkE9;
} D;
extern D *D_80159618;
extern C *D_8015A6F0;
extern D *D_8016B8E8;
void func_800FCEB4(s32);
s32 func_80104B2C(void);
f32 func_80107584(C *);
s32 func_8012E040(s32);

void func_8010D70C(void) {
    s32 n;

    switch (D_8015A6F0->unk4) {
        case 0:
            D_8015A6F0->unk10 = 0;
            D_8015A6F0->unk4++;
        case 1:
            if (D_80159618->unk82 & 0x10) {
                if (D_8015A6F0->unk48 == 8 && func_8012E040(D_8015A6F0->unk20) != 0) {
                    D_8015A6F0->unk18 = func_80104B2C();
                    if (D_8015A6F0->unk18 != 0) {
                        D_8015A6F0->unk4++;
                        return;
                    }
                }
                if (func_8012E040(D_8015A6F0->unk20 / 15) != 0) {
                    D_8015A6F0->unkC = 0x4000;
                    return;
                }
            }
            D_8015A6F0->unkC = 0x800;
            n = (s32)(D_8015A6F0->unk20 * func_80107584(D_8015A6F0));
            if (D_8015A6F0->unk1C < 7) {
                if (D_8015A6F0->unk1C >= 5 && (D_80159618->unkE9 & 8)
                    && D_8015A6F0->unk4C - D_8015A6F0->unk3C >= 0x29) {
                    n = 1000;
                }
            }
            if (func_8012E040(n) != 0) {
                D_8015A6F0->unkE = 0xC030;
            }
            if (D_8016B8E8->unk14 == 0xBD && D_8016B8E8->unk18 > 0) {
                D_8015A6F0->unk10 = 0x8000;
            }
            if (D_8016B8E8->unk14 == 0xB1) {
                D_8015A6F0->unkC |= D_8015A6F0->unk10;
            }
            break;
        case 2:
            if (--D_8015A6F0->unk18 <= 0) {
                D_8015A6F0->unkC = 0x10;
                D_8015A6F0->unk4 = 0;
            }
            break;
        default:
            func_800FCEB4(0);
            break;
    }
}
