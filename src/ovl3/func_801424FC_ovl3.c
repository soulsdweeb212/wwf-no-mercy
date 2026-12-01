#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA[0x20];
} Costume;

extern Costume D_80106380;

s32 func_801424FC_ovl3(u32 arg0) {
    switch (arg0) {
        case 1:
            return D_80106380.unk0;
        case 3:
            return D_80106380.unk1;
        case 6:
            return D_80106380.unk4;
        case 7:
            return D_80106380.unk7;
        case 8:
            return D_80106380.unk5;
        case 9:
            return D_80106380.unk6;
        case 10:
            return D_80106380.unk8;
        case 11:
            return D_80106380.unk9;
        case 12:
            return D_80106380.unk3;
        case 4:
            return D_80106380.unk2;
        case 0:
        case 13:
            return 0x41;
        case 15:
            return 0x81;
        default:
            return 0;
    }
}
