#include "common.h"

extern u8 D_800A875C[];
extern u16 D_8014DC30[];
extern u16 D_8014DC40;

void func_80132940(s32 arg0, u16 *arg1) {
    s32 i;
    s32 mask;
    u16 res;
    s32 bits;
    s32 m2;
    s32 v;
    s32 e;
    s32 k;

    bits = 0;
    res = *arg1 & 0x1FC0;
    for (i = 0; i < 8; i++) {
        switch (D_800A875C[4 + arg0 * 9 + i]) {
        case 0: mask = 0x8000; break;
        case 1: mask = 0x4000; break;
        case 2: mask = 0x20; break;
        case 3: mask = 0x10; break;
        case 8: mask = 0x2000; break;
        case 4: mask = 8; break;
        case 5: mask = 4; break;
        case 6: mask = 2; break;
        case 7: mask = 1; break;
        }
        v = *arg1;
        m2 = bits | mask;
        bits = m2;
        if (mask & v) {
            e = D_8014DC30[i];
            *arg1 = v & ~mask;
            res |= e;
        }
    }
    k = ~m2 & -0x1FC1;
    if (*arg1 & k) {
        res |= D_8014DC40;
    }
    *arg1 = res;
}
