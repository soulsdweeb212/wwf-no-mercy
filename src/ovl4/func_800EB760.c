#include "common.h"

typedef struct Man {
    char pad0[0x30];
    s32 unk30;
    s32 unk34;
    char pad38[0x50];
    u16 unk88;
} Man;

void func_800EB760(Man *man) {
    man->unk30 = -1;
    man->unk34 = -1;
    man->unk88 &= 0xFFFB;
}
