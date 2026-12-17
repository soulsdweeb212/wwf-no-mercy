#include "common.h"

extern s32 D_8012E038[];

s32 func_8010EF5C_ovl2(s32 arg0, s32 arg1) {
    return D_8012E038[(arg0 & 0xFF)] + (arg1 * 8);
}
