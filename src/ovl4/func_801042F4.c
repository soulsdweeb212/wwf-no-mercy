#include "common.h"

typedef struct Brain {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    s16 unkC;
    char padE[0xA];
    s32 unk18;
} Brain;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
} Man;

extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;

void func_800FCEB4(s32);
s32 func_801043B4(void *);

void func_801042F4(void) {
    switch (D_8015A6F0->unk4) {
    case 0:
        D_8015A6F0->unk18 = func_801043B4(D_8015A6F0);
        D_8015A6F0->unk4++;
        break;
    case 1:
        if (--D_8015A6F0->unk18 <= 0) {
            D_8015A6F0->unkC = 0x20;
            D_8015A6F0->unk4++;
            return;
        }
        break;
    case 2:
        if (D_8016B8E8->unk14 != 0x6B) {
            func_800FCEB4(0);
        }
        break;
    }
}
