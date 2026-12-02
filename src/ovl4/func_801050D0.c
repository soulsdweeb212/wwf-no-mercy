#include "common.h"

typedef struct Brain {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    s16 unkC;
    char padE[0x16];
    s32 unk24;
} Brain;

extern Brain *D_8015A6F0;

void func_800FCEB4(s32);

void func_801050D0(void) {
    switch (D_8015A6F0->unk4) {
    case 0:
        D_8015A6F0->unkC = 2;
        D_8015A6F0->unk4++;
        break;
    case 1:
        if (D_8015A6F0->unk24 != 0x35) {
            func_800FCEB4(0);
        }
        break;
    }
}
