#include "common.h"

extern s16 D_8015832C;
extern u16 D_80158218[];

void func_8010B5D4_ovl3(s32 a, s32 b) {
    if (D_8015832C < 0) {
        D_8015832C = 0;
    }
    D_80158218[D_8015832C++] = a | (b << 8);
    if (D_8015832C >= 0x40) {
        D_8015832C = 0;
    }
}
