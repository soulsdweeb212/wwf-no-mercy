#include "common.h"

s32 func_8012E1B4(s32 arg0) {
    s32 t;
    arg0 += 0x1200;
    t = arg0 / 1024;
    return t & 3;
}
