#include "common.h"

s8 *func_80141A78_ovl3(s32, s8 *);
s32 func_80141AFC_ovl3(s32);
extern s8 *D_8015B898;

s32 func_80141B58_ovl3(s32 arg0, s8 *arg1) {
    s8 *p;

    switch (arg0) {
        case 0xD:
            arg1[1] = func_80141A78_ovl3(0xD, D_8015B898)[2];
        case 0:
            arg1[0] = func_80141A78_ovl3(0, D_8015B898)[1];
            break;
        case 0xF:
        case 0x10:
            arg1[0] = func_80141A78_ovl3(0xD, D_8015B898)[1];
            break;
        default:
            p = func_80141A78_ovl3(arg0, D_8015B898);
            arg1[0] = func_80141AFC_ovl3(p[1]);
            arg1[1] = func_80141AFC_ovl3(p[2]);
            break;
    }
    return arg1[0] | ((u8)arg1[1] << 8);
}
