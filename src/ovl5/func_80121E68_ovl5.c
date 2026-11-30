#include "common.h"

void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
extern u32 D_8016D9D4;

void func_80121E68_ovl5(u8 arg0) {
    s32 x;
    s32 y;

    if (arg0 != 0) {
        x = 0x58;
        y = 0x28;
        switch (D_8016D9D4) {
        case 0:
        case 1:
        case 2:
            func_801390A8_ovl5(1, 1, x, y, 0xB4, 0x2A, 0x4A88, 0x4A87, -1, -1, 1);
            func_801390A8_ovl5(1, 0, x, y, 0xB4, 0x2A, 0x4A86, 0x4A85, 1, -1, 1);
            break;
        case 3:
            func_801390A8_ovl5(1, 1, x, y, 0xB4, 0x2A, 0x4A84, 0x4A83, -1, -1, 1);
            func_801390A8_ovl5(1, 0, x, y, 0xB4, 0x2A, 0x4A82, 0x4A81, 1, -1, 1);
            break;
        case 4:
            func_801390A8_ovl5(1, 1, x, y, 0xA0, 0x32, 0x4A7A, 0x4A79, -1, -1, 1);
            func_801390A8_ovl5(1, 0, x, y, 0xA0, 0x32, 0x4A78, 0x4A77, 1, -1, 1);
            break;
        case 5:
            func_801390A8_ovl5(1, 1, x, y, 0x8C, 0x2A, 0x4A76, 0x4A75, -1, -1, 1);
            func_801390A8_ovl5(1, 0, x, y, 0x8C, 0x2A, 0x4A74, 0x4A73, 1, -1, 1);
            break;
        case 6:
            func_801390A8_ovl5(1, 1, x, y, 0x96, 0x2A, 0x4A8C, 0x4A8B, -1, -1, 1);
            func_801390A8_ovl5(1, 0, x, y, 0x96, 0x2A, 0x4A8A, 0x4A89, 1, -1, 1);
            break;
        default:
            return;
        }
        func_801409D4_ovl5(1, 1, 8, 0xFFD8FFAA, 0, 0);
        func_801409D4_ovl5(1, 0, 8, 0xFFFBA329, 0, 0);
        func_801409D4_ovl5(1, 0, 0x21, 0, 0, 0);
        func_801409D4_ovl5(1, 1, 0x10, 0xA, 0, 1);
        func_801409D4_ovl5(1, 1, 0, 5, -0x64, 0);
    } else {
        func_801409D4_ovl5(1, 1, 0xF, 5, 0, 1);
    }
}
