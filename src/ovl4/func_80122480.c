#include "common.h"

typedef struct Man {
    char pad0[0xC];
    s32 unkC;
    char pad10[0x5C];
    s32 unk6C;
    char pad70[0x12];
    u16 unk82;
    char pad84[8];
    u16 unk8C;
    char pad8E[6];
    u16 unk94;
    char pad96[8];
    s16 unk9E;
    char padA0[0x49];
    u8 unkE9;
} Man;

extern s32 D_80097EC0;
extern s32 D_800A9950;

s32 func_800173C0(s32);

void func_80122480(Man *man, Man *other) {
    if ((D_800A9950 & 0x2000) && (man->unk82 & 1) && man->unkC != other->unk9E && man->unk9E != other->unk9E && (man->unkE9 & other->unkE9 & 0x10)) {
        if (D_80097EC0 & 0x80000) {
            man->unk8C |= 0x1000;
            other->unk8C |= 0x2000;
            man->unk6C = other->unk9E;
            return;
        }
        man->unk94 |= 0x400;
        man->unk6C = other->unk9E;
        func_800173C0(1);
    }
}
