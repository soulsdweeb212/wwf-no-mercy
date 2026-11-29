#include "common.h"

s32 func_8012E1CC(s32 arg0) {
    s32 t;
    arg0 += 0x1100;
    t = arg0 / 512;
    return t & 7;
}
