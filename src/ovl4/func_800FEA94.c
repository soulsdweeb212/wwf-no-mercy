#include "common.h"

typedef struct Brain {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    s16 unkC;
    char padE[0xA];
    s32 unk18;
} Brain;

extern Brain *D_8015A6F0;

void func_800FCEB4(s32);
s32 func_8012DFF4(void *);

void func_800FEA94(void) {
    switch (D_8015A6F0->unk4) {
    case 0:
        D_8015A6F0->unkC = 0x10;
        D_8015A6F0->unk18 = func_8012DFF4(D_8015A6F0) & 0xC;
        D_8015A6F0->unk4++;
        break;
    case 1:
        D_8015A6F0->unkC = 0x10;
        if (--D_8015A6F0->unk18 < 0) {
            func_800FCEB4(0);
        }
        break;
    }
}
