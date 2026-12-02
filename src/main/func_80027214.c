#include "common.h"

s32 func_80027BEC(s32);
s32 func_80029A04();

s32 func_80027214(void) {
    s32 temp_v0;

    temp_v0 = func_80029A04();
    func_80027BEC(temp_v0);
    return temp_v0;
}
