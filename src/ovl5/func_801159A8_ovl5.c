#include "common.h"

void func_801159A8_ovl5(s32 *arg0, s32 *arg1) {
    s32 temp_v1;

    temp_v1 = *arg0;
    if (temp_v1 == 0) {
        *arg1 = 0;
        return;
    }
    if (temp_v1 == 0x1F) {
        *arg1 = 0;
        *arg0 = 0xB;
        return;
    }
    *arg0 = temp_v1 - 1;
    *arg1 = (temp_v1 - 1) / 10;
    *arg0 = (*arg0 % 10) + 1;
}