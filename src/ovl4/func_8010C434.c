#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
} Man;
typedef struct Brain {
    char pad0[0xC];
    s16 unkC;
    s16 unkE;
} Brain;

extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;

void func_800FCEB4(s32);

void func_8010C434(void) {
    if (D_8016B8E8->unk14 == 1) {
        D_8015A6F0->unkE = 8;
        D_8015A6F0->unkC = 0x400;
        return;
    }
    if (D_8016B8E8->unk14 != 0x6F) {
        func_800FCEB4(0);
    }
}
