#include "common.h"

extern s16 D_80048178[];
extern u8 D_800A946E;
extern u8 D_800A10CC[];
extern u8 D_8004FD18[];
extern s8 D_8004FDE8[];
struct E { s8 a, b, c, d; };
extern struct E D_80076568[];

s16 func_800181F4(void) {
    return D_80048178[D_800A946E];
}

void func_80018480(s8 arg0, u8 arg1, s8 arg2, s8 arg3) {
    s8 v;
    if (arg0 >= 0) {
        v = arg1 & 0x7F;
        if (D_800A10CC[arg0] != 0) {
            if (v >= 2) {
                v = v + 1;
                arg2 = arg2 + 1;
                arg3 = arg3 + 1;
            } else {
                v = v + 2;
            }
        }
        D_80076568[arg0].a = v;
        D_80076568[arg0].b = arg2;
        D_80076568[arg0].c = arg3;
        D_80076568[arg0].d = 0;
    }
}

s32 func_80018510(u32 arg0, u16 arg1) {
    switch (arg1) {
    case 0:
        return D_8004FDE8[arg0 & 0xF];
    case 1:
        return D_8004FD18[(arg0 >> 4) & 0xF];
    case 2:
        return D_8004FD18[(arg0 >> 8) & 0xF];
    case 3:
        return (s32)(arg0 << 16) >> 28;
    default:
        return -1;
    }
}

void func_800187B0(s8 *arg0, s16 *arg1, s8 *arg2) {
    if (arg0 != 0 && arg1 != 0) {
        while (*arg2 != 0) {
            if (*arg1 != 0) {
                *(s16 *)(arg0 + (*arg2 << 3)) = *arg1;
            }
            arg2++;
            arg1++;
        }
    }
}
