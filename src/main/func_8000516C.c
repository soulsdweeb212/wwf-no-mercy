#include "common.h"

s32 func_8000516C(s32 arg0, s32 b) {
    s32 a = arg0;
    s32 sum;
    if ((a & 0x1F) || (b & 0x1F)) return 0;
    sum = a + b;
    return ((a < 0) | (sum > 0xBFFF)) ^ 1;
}
