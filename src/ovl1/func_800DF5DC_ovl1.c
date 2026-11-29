#include "common.h"

s32 func_800DF28C_ovl1();
s32 func_800DF570_ovl1(s32);

void func_800DF5DC_ovl1(void) {
    s32 temp_v0;

    temp_v0 = func_800DF28C_ovl1();
    if (temp_v0 != 0) {
        func_800DF570_ovl1(temp_v0);
    }
}