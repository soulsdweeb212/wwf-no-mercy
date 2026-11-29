#include "common.h"

typedef struct { s32 f0; s32 f4; char p8[4]; s16 fC; char pe[0x16]; s32 f24; char p28[0x20]; s32 f48; char p4c[0x1C]; f32 f68; char p6c[0x10]; f32 f7C; char p80[2]; u16 f82; char p84[2]; s16 f86; } P;
extern P *D_8015A6F0;
extern s32 D_800A9950;
extern void func_800FCEB4(s32);
extern s16 func_800FD934();

void func_800FEB14(void) {
    if (D_8015A6F0->f48 != 0xF) {
        func_800FCEB4(0);
        return;
    }
    switch (D_8015A6F0->f4) {
    case 0:
        D_8015A6F0->f86 = 0;
        if (D_8015A6F0->f68 > D_8015A6F0->f7C) {
            D_8015A6F0->fC = func_800FD934();
        } else {
            D_8015A6F0->f4++;
        }
        break;
    case 1:
        if (D_8015A6F0->f0 == 8 && !(D_8015A6F0->f82 & 1) && !(D_800A9950 & 0x4000)) {
            func_800FCEB4(0);
        } else {
            D_8015A6F0->f4 = 4;
        }
        break;
    case 2:
        if (D_8015A6F0->f24 == 0x35) {
            D_8015A6F0->f4++;
        } else {
            func_800FCEB4(0);
        }
        break;
    case 3:
        switch (D_8015A6F0->f24) {
        case 0x35:
            break;
        case 1:
            D_8015A6F0->f4++;
            break;
        case 0x2F:
            break;
        default:
            func_800FCEB4(0);
        }
        break;
    case 4:
        D_8015A6F0->fC = 0x20;
        func_800FCEB4(0);
        break;
    }
}
