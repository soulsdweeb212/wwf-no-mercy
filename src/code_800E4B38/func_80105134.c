#include "common.h"

typedef struct C {
    char pad0[0xC];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0xA];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    char pad28[0x14];
    s16 unk3C;
    char pad3E[0xA];
    s32 unk48;
    s16 unk4C;
    char pad4E[0x34];
    u16 unk82;
} C;
typedef struct D {
    char pad0[0xA2];
    s16 unkA2;
    char padA4[0x10];
    s16 unkB4;
    char padB6[0x33];
    u8 unkE9;
} D;
extern f64 D_80150138;
extern f64 D_80150140;
extern D *D_80159618;
extern C *D_8015A6F0;
extern D *D_8016B8E8;
void func_800FCEB4(s32);
f32 func_80107584(C *);
s32 func_8012E040(s32);

void func_80105134(void) {
    f32 f;

    f = func_80107584(D_8015A6F0);
    if (D_8015A6F0->unk1C < 7) {
        if (D_8015A6F0->unk1C >= 5 && (D_80159618->unkE9 & 8)
            && D_8015A6F0->unk4C - D_8015A6F0->unk3C >= 0x29) {
            f *= D_80150138;
        }
    }
    if (func_8012E040((s32)(D_8015A6F0->unk20 * f)) != 0) {
        if (func_8012E040((s32)(D_8015A6F0->unk20 * D_80150140)) != 0) {
            switch (D_8015A6F0->unk48) {
                case 11:
                    if (func_8012E040(0x1F4) != 0) {
                        D_8015A6F0->unk10 = 0x8000;
                    } else {
                        D_8015A6F0->unk10 = 0x20;
                    }
                    break;
                case 8:
                case 25:
                case 26:
                    D_8015A6F0->unk10 = 0x10;
                    break;
                default:
                    D_8015A6F0->unk10 = 0x4000;
                    break;
            }
        } else {
            D_8015A6F0->unk10 = 0x4000;
        }
        switch (D_8015A6F0->unk24) {
            case 16:
                if (!(D_8015A6F0->unk82 & 0xE0FE) || D_8016B8E8->unkB4 >= 3) {
                    D_8015A6F0->unkE = D_8015A6F0->unk10;
                    D_8015A6F0->unkC = D_8015A6F0->unk10;
                }
                break;
            case 17:
            case 18:
                if (!(D_8015A6F0->unk82 & 0xE0FE) || D_8016B8E8->unkA2 >= 3) {
                    D_8015A6F0->unkE = D_8015A6F0->unk10;
                    D_8015A6F0->unkC = D_8015A6F0->unk10;
                }
                break;
            default:
                func_800FCEB4(0);
                break;
        }
    }
}
