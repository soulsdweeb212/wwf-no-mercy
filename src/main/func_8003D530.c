#include "common.h"

s32 __osPiGetAccess();
s32 __osPiRelAccess();
s32 func_8003D3C0(s32, s32, s32);

s32 func_8003D530(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;

    __osPiGetAccess();
    temp_s0 = func_8003D3C0(arg0, arg1, arg2);
    __osPiRelAccess();
    return temp_s0;
}
