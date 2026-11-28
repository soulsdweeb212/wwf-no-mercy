#include "common.h"

typedef struct {
    u8 p0[4]; s32 unk4;
    u8 p8[4]; s16 unkC; s16 unkE;
    u8 p10[0x24 - 0x10]; s32 unk24;
    u8 p28[0x68 - 0x28]; f32 unk68;
    u8 p6C[0x7C - 0x6C]; f32 unk7C;
} A6F0;
extern A6F0 *D_8015A6F0;
extern void func_800FCEB4(s32);
extern s32 func_800F9288(void);

void func_8010B004(void) {
    switch (D_8015A6F0->unk4) {
    case 0:
        switch (D_8015A6F0->unk24) {
        case 2:
            do { D_8015A6F0->unkC = 4; } while (0);
            break;
        case 0x2A:
        case 0x37:
            D_8015A6F0->unkC = 4;
            break;
        case 4:
            do { D_8015A6F0->unk4++; } while (0);
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 1:
        if (D_8015A6F0->unk24 == 2) {
            D_8015A6F0->unkC = 4;
            D_8015A6F0->unk4++;
        } else if (D_8015A6F0->unk24 != 4) {
            func_800FCEB4(0);
        }
        break;
    case 2:
        switch (D_8015A6F0->unk24) {
        case 2:
            if (D_8015A6F0->unk68 < D_8015A6F0->unk7C) {
                D_8015A6F0->unkE = 0x4000;
                D_8015A6F0->unkC = 0x4000;
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        case 0xA:
            D_8015A6F0->unk4 = 5;
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 3:
        switch (D_8015A6F0->unk24) {
        case 0xA:
            break;
        case 0x2F:
            break;
        case 1:
            if (func_800F9288() == 0) {
                func_800FCEB4(0);
            }
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 4:
    case 5:
        break;
    }
}
