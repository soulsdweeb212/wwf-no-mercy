#include "common.h"

typedef struct Brain {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    char padE[2];
    u16 unk10;
    char pad12[0x12];
    s32 unk24;
} Brain;

extern Brain *D_8015A6F0;

void func_800FCEB4(s32);
s32 func_8012E040(s32);

void func_801074E4(void) {
    switch (D_8015A6F0->unk4) {
    case 0:
        if (func_8012E040(0x1F4) != 0) {
            D_8015A6F0->unk10 = 0x8000;
        } else {
            D_8015A6F0->unk10 = 0x4000;
        }
        D_8015A6F0->unk4++;
        break;
    case 1:
        if (D_8015A6F0->unk24 == 0x23) {
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            return;
        }
        func_800FCEB4(0);
        break;
    }
}
