#include "common.h"

extern s8 D_800BD929;
extern s16 D_8014DCA4[];
typedef struct { u8 p0[0x54]; s32 f54; u8 p1[0xF2-0x58]; u8 fl; } S;

void func_80137F24(S *a) {
    if (a->fl & 1) {
        a->f54++;
        if (D_8014DCA4[D_800BD929] < a->f54) {
            a->fl |= 2;
        }
    } else {
        a->fl &= 0xFD;
        a->f54 = 0;
    }
}
