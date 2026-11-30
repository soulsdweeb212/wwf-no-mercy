#include "common.h"

extern s16 D_8015832C;
extern u8 D_80158217[];

s32 func_8010B63C_ovl3(s32 n) {
    s32 i = D_8015832C - n;

    if (i <= 0) {
        i = -1;
    } else {
        i = D_80158217[i * 2];
    }
    return i;
}
