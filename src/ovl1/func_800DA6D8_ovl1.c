#include "common.h"

void func_80027884(s32, s32);

void func_800DA6D8_ovl1(s32 a, s32 b) {
    if (a >= 0) {
        if (b < 0) {
            b = 0;
        }
        if (b >= 0x7F) {
            b = 0x7F;
        }
        func_80027884(a, b);
    }
}
