#include "common.h"

extern s16 D_80048178[];
extern u8 D_800A946E;
extern u8 D_800A10CC[];
extern u8 D_8004FD18[];
extern s8 D_8004FDE8[];
struct E { s8 a, b, c, d; };
extern struct E D_80076568[];

s16 func_800181F4(void);

void func_80018480(s8 arg0, u8 arg1, s8 arg2, s8 arg3);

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

