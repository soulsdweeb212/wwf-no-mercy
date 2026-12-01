#include "common.h"

typedef struct Man {
    char pad0[0xE9];
    u8 unkE9;
    char padEA;
    u8 unkEB;
    char padEC[2];
    u8 unkEE;
} Man;

s32 func_801128C8(Man *, Man *, s32);

void func_80136FBC(Man *arg0, Man *arg1, s32 buttons) {
    if ((arg0->unkEE & 4) || !(arg1->unkEE & 4)) {
        if (!(arg0->unkE9 & 1) && !(arg1->unkEB & 4) && (buttons & 0xC030)) {
            arg1->unkEB |= 4;
            if (func_801128C8(arg0, NULL, 0)) {
                arg1->unkEB |= 8;
            }
        }
    }
}
