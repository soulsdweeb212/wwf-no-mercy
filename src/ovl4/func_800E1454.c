#include "common.h"

extern s16 D_80154632;
extern s16 D_80154634;
void func_800DDA6C();

void func_800E1454(s16 arg0, s16 arg1) {
    if (arg0 == 9) {
        D_80154632 = arg1;
        if ((arg1 << 0x10) > 0) {
            func_800DDA6C();
        } else {
            D_80154634 = -1;
        }
    }
}


