#include "common.h"

typedef struct Man {
    char pad0[0x9E];
    s16 unk9E;
    char padA0[0xA];
    s16 unkAA;
    s16 unkAC;
    char padAE[0x10];
    s16 unkBE;
    s16 unkC0;
    char padC2[0x2C];
    u8 unkEE;
} Man;
extern s32 D_80097EC0;
extern u16 D_801465B0[];
extern u16 D_801465C0[];
extern u16 D_8016B650;
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);

void func_8011CD60(Man *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 2) {
        arg0->unkAA += arg1;
        if (arg0->unkAA > arg0->unkAC) {
            arg0->unkAA = arg0->unkAC;
        }
        if (arg0->unkAA <= 0) {
            arg0->unkAA = 0;
            if ((D_80097EC0 & 0x1000) && arg0->unk9E < 2) {
                if (D_80097EC0 & 0x400000) {
                    if (!(D_8016B650 & D_801465B0[arg0->unk9E])) {
                        if (func_8012E040(250) != 0) {
                            D_8016B650 |= D_801465C0[arg0->unk9E];
                        }
                        D_8016B650 |= D_801465B0[arg0->unk9E];
                    }
                } else if (func_8012E040(500) != 0) {
                    D_8016B650 |= D_801465C0[arg0->unk9E];
                }
            }
        }
    }
    switch (arg2) {
    case 0:
    case 2:
        arg0->unkBE = func_8012E0DC(arg1);
        if (arg1 < 0) {
            arg0->unkC0 = 30;
            arg0->unkEE |= 0x20;
        }
        break;
    case 1:
        break;
    }
}
