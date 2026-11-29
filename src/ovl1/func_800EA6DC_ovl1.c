#include "common.h"

void func_80017C64(s32, s32, s32);
extern s32 D_800A10D4;
extern s32 D_800A872C;

s32 func_800EA6DC_ovl1(void) {
    s32 r = -1;

    switch (D_800A872C) {
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x50:
    case 0x52:
    case 0x55:
    case 0x61:
    case 0x62:
    case 0x63:
        r = 0;
        break;
    case 0x56:
    case 0x57:
        r = D_800A10D4;
        break;
    case 0x58:
        func_80017C64(0, 8, 0);
        break;
    case 0x2A:
        r = 10;
        break;
    case 0x6D:
    case 0x6E:
        func_80017C64(0, 0x10, 0);
        break;
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6B:
        break;
    default:
        func_80017C64(0, 0, 0);
        break;
    }
    return r;
}
