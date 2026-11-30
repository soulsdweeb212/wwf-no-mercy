#include "common.h"

s32 func_8010F058_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 != arg1) {
        if ((arg0 - arg1) & 0x800) {
            arg0 += arg2;
            if (!((arg0 - arg1) & 0x800)) {
                arg0 = arg1;
            }
        } else {
            arg0 -= arg2;
            if ((arg0 - arg1) & 0x800) {
                arg0 = arg1;
            }
        }
    }
    return arg0 & 0xFFF;
}
