#include "common.h"

s32 func_8000A888(s32, s32);
s32 func_8010ADC4_ovl3();
s32 func_8010ADF4_ovl3(s32);

void func_8010ACD4_ovl3(s32 arg0) {
    s32 temp_s0;

    temp_s0 = func_8010ADC4_ovl3();
    func_8000A888(temp_s0, func_8010ADF4_ovl3(arg0) & 3);
}