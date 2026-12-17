#include "common.h"

s32 func_800DF28C_ovl1();
s32 func_800DF570_ovl1(s32);

void func_800DF5DC_ovl1(void) {
    s32 ret;

    ret = func_800DF28C_ovl1();
    if (ret != 0) {
        func_800DF570_ovl1(ret);
    }
}
