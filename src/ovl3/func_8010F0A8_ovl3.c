#include "common.h"

extern s16 D_8015832C;
extern s32 D_8015B9E0;
s32 func_8010DAF8_ovl3(s32, s32, s32);

s32 func_8010F0A8_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 < 0x2B) {
        return arg0;
    }
    switch (arg0 & 0x7F00) {
    case 0x400:
        do {
            arg0 = func_8010DAF8_ovl3(arg1, arg0, arg2);
        } while (arg0 & 0x400);
        return arg0;
    case 0x200:
        if (D_8015832C > 0) {
            D_8015832C--;
            D_8015B9E0 = 0x403;
            arg0 = 0x200;
        } else {
            arg0 = -1;
        }
        break;
    case 0:
        arg0 = -1;
        break;
    default:
        arg0 = 0x2A;
        break;
    }
    return arg0;
}
