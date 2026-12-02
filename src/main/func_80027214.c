#include "common.h"

s32 func_80027BEC(s32);
s32 func_80029A04();

s32 func_80027214(void) {
    s32 ret;

    ret = func_80029A04();
    func_80027BEC(ret);
    return ret;
}
