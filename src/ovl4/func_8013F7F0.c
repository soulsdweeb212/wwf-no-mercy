#include "common.h"

typedef struct Man {
    char pad0[0xAE];
    s16 unkAE;
    char padB0[0x3E];
    u8 unkEE;
} Man;

void func_8013F7F0(Man *man, s32 arg1) {
    if (arg1 & 0x2000) {
        if (man->unkEE & 4) {
            man->unkEE &= 0xFB;
            man->unkAE = 0x32;
        }
    }
}
