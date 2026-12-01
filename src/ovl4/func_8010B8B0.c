#include "common.h"

typedef struct {
    char pad0[0xC];
    u16 unkC;
    u16 unkE;
    char pad10[0x14];
    s32 unk24;
} StateA6F0;
extern StateA6F0 *D_8015A6F0;
void func_800FCEB4(s32);

void func_8010B8B0(void) {
    switch (D_8015A6F0->unk24) {
    case 2:
        D_8015A6F0->unkE = 0xF00;
        break;
    case 4:
        break;
    default:
        func_800FCEB4(0);
        break;
    }
}
