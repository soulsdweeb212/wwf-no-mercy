#include "common.h"

typedef struct Man {
    char pad0[0xAC];
    s16 unkAC;
    char padAE[0x3B];
    u8 unkE9;
    char padEA[7];
    u8 unkF1;
} Man;

extern s32 D_80097EC0;

void func_8011D7EC(Man *man) {
    if (man->unkE9 & 2) {
        if ((man->unkF1 & 2) && man->unkAC < 0xF9 && (!(D_80097EC0 & 0x400000) || (man->unkE9 & 8))) {
            man->unkF1 &= 0xFD;
        }
    }
}
