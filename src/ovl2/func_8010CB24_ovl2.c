#include "common.h"

s32 func_8000A830(s32, s32);
s32 func_8010CAFC_ovl2();
s32 func_8010CB10_ovl2(s32);

void func_8010CB24_ovl2(s32 arg0) {
    s32 temp_s0;

    temp_s0 = func_8010CAFC_ovl2();
    func_8000A830(temp_s0, func_8010CB10_ovl2(arg0));
}