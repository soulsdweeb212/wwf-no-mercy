#include "common.h"

typedef struct Man {
    char pad0[0xDC];
    u16 unkDC;
    char padDE[0xB];
    u8 unkE9;
} Man;

extern s32 D_80097EC0;
extern s32 D_800A9950;

void func_80137F84(Man *man) {
    if ((D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40) && (man->unkE9 & 0x10)) {
        man->unkDC++;
    }
}
