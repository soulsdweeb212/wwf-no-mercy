#include "common.h"

void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
extern u32 D_8016D9D4;

void func_80123E40_ovl5(u8 arg0) {
    s32 y;

    if (arg0 != 0) {
        y = 0x78;
        if (D_8016D9D4 - 4 < 2) {
            y = 0x46;
        }
        func_801390A8_ovl5(1, 0x27, 0x104, y, 0x50, 0x50, 0x4A96, 0x4A95, -1, -1, 0x1001);
        func_801409D4_ovl5(1, 0x27, 8, 0xFF1E1E1E, 0, 0);
        func_801409D4_ovl5(1, 0x27, 0x10, 0xA, 0, 0);
        if (D_8016D9D4 - 4 < 2) {
            func_801390A8_ovl5(1, 0x2A, 0x104, y + 0x46, 0x50, 0x50, 0x4A96, 0x4A95, -1, -1, 0x1001);
            func_801409D4_ovl5(1, 0x2A, 8, 0xFF1E1E1E, 0, 0);
            func_801409D4_ovl5(1, 0x2A, 0x10, 0xA, 0, 0);
            func_801390A8_ovl5(1, 0x38, 0x104, y + 0x23, 0x18, 0x18, 0x4A9E, 0x4A9D, -1, -1, 0);
            func_801409D4_ovl5(1, 0x38, 0x10, 0xA, 0, 0);
        }
    } else {
        func_801409D4_ovl5(1, 0x27, 0xF, 5, 0, 0);
        if (D_8016D9D4 - 4 < 2) {
            func_801409D4_ovl5(1, 0x2A, 0xF, 5, 0, 0);
            func_801409D4_ovl5(1, 0x38, 0xF, 5, 0, 0);
        }
    }
}
