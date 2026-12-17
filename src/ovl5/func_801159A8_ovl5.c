#include "common.h"

void func_801159A8_ovl5(s32 *arg0, s32 *arg1) {
    s32 val;

    val = *arg0;
    if (val == 0) {
        *arg1 = 0;
        return;
    }
    if (val == 0x1F) {
        *arg1 = 0;
        *arg0 = 0xB;
        return;
    }
    *arg0 = val - 1;
    *arg1 = (val - 1) / 10;
    *arg0 = (*arg0 % 10) + 1;
}
