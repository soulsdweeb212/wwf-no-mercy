#include "common.h"

s32 func_8002B78C(s32);
extern s32 D_8008D2C4;
extern s32 D_8008D2C8;
extern s32 D_8008D2CC;
extern s32 D_8008D2D0;

void func_80027E54(s32 arg0) {
    s32 size;

    size = arg0;
    if (size < 0x40) {
        size = 0x40;
    } else if (size >= 0x401) {
        size = 0x400;
    }
    D_8008D2D0 = func_8002B78C(size * 8);
    D_8008D2CC = size;
    D_8008D2C8 = 0;
    D_8008D2C4 = 0;
}
