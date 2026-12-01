#include "common.h"

s8 *func_80141A78_ovl3(s32, s8 *);
extern s8 *D_8015B898;
extern u8 D_8014E3DC[];

void func_80141C38_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s8 *p;

    switch (arg0) {
        case 0xD:
            p = func_80141A78_ovl3(0xD, D_8015B898);
            p[2] = arg2;
        case 0:
            p = func_80141A78_ovl3(0, D_8015B898);
            p[1] = arg1;
            break;
        case 0xF:
        case 0x10:
            p = func_80141A78_ovl3(0xD, D_8015B898);
            p[1] = arg1;
            break;
        default:
            p = func_80141A78_ovl3(arg0, D_8015B898);
            p[1] = D_8014E3DC[arg1];
            p[2] = D_8014E3DC[arg2];
            break;
    }
}
