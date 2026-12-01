#include "common.h"

s32 func_80137160_ovl3();
s32 func_8000AF68(s32);

s32 func_80134830_ovl3(s32 arg0) {
    if (func_80137160_ovl3(arg0) == 0) {
        return 0;
    }
    if (func_8000AF68(arg0) == 0) {
        return -1;
    }
    return 0;
}
