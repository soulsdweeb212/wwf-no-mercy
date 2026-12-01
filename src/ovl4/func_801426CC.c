#include "common.h"

typedef struct Man {
    char pad0[0x3C];
    s32 unk3C;
    char pad40[0x9E - 0x40];
    s16 unk9E;
    char padA0[0xEF - 0xA0];
    u8 unkEF;
} Man;
typedef struct Item {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    char pad10[0xB4 - 0x10];
} Item;
extern Item D_8016AE10[];

void func_801426CC(Man *arg0, Man *arg1) {
    arg0->unk3C = arg1->unk3C;
    D_8016AE10[arg0->unk3C].unk8 = arg0->unk9E;
    D_8016AE10[arg0->unk3C].unkC = arg0->unk9E;
    arg0->unkEF = arg1->unkEF;
    arg1->unkEF = 0;
}
