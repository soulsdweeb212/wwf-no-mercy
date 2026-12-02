#include "common.h"

typedef struct Brain {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    s16 unkC;
    char padE[0x82];
    f32 unk90;
} Brain;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
} Man;

extern f64 D_801506A0;
extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;

void func_800FCEB4(s32);

void func_8010C48C(void) {
    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_8015A6F0->unk90 < D_801506A0) {
            D_8015A6F0->unkC = 0x10;
            D_8015A6F0->unk4++;
            return;
        }
        break;
    case 1:
        if (D_8016B8E8->unk14 != 0x4C) {
            func_800FCEB4(0);
        }
        break;
    }
}
