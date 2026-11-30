#include "common.h"

void func_801454E0_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 *temp_a1;
    s32 *temp_a2;
    s32 temp_v1;

    temp_a1 = (arg1 * 4) + arg0;
    temp_a2 = (arg2 * 4) + arg0;
    temp_v1 = *temp_a1;
    *temp_a1 = *temp_a2;
    *temp_a2 = temp_v1;
}