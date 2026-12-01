#include "common.h"

extern s32 D_80097EC0;

s32 func_80109EF8_ovl3(s32 arg0) {
    if (arg0 & 0x01000000) return 0xE;
    if (arg0 & 0x02000000) return 0xF;
    if (arg0 & 0x40000) return 0xC;
    if (arg0 & 0x800) return 0;
    if (arg0 & 0x2000) return 2;
    if (arg0 & 0x4000) return 3;
    if (arg0 & 0x10000) return 5;
    if (arg0 & 0x20000) return 0xD;
    if (arg0 & 0x80000) return 6;
    if (arg0 & 0x8000) return 4;
    if (arg0 & 0x100000) return 7;
    if (arg0 & 0x200000) return 8;
    if (arg0 & 0x400000) return 9;
    if (D_80097EC0 & 0x1000) {
        if (arg0 & 0xE0000000) {
            return 0xB;
        }
    }
    return 1;
}
