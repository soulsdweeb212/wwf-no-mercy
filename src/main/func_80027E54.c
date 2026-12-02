#include "common.h"

s32 func_8002B78C(s32);
extern s32 D_8008D2C4;
extern s32 D_8008D2C8;
extern s32 D_8008D2CC;
extern s32 D_8008D2D0;

void func_80027E54(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    if (var_s0 < 0x40) {
        var_s0 = 0x40;
    } else if (var_s0 >= 0x401) {
        var_s0 = 0x400;
    }
    D_8008D2D0 = func_8002B78C(var_s0 * 8);
    D_8008D2CC = var_s0;
    D_8008D2C8 = 0;
    D_8008D2C4 = 0;
}
