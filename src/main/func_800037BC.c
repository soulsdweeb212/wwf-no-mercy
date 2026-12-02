#include "common.h"

s32 func_80027778(s32, s16);
extern s32 D_80043620;

void func_800037BC(s16 arg0) {
    if (D_80043620 != 0) {
        func_80027778(D_80043620, arg0);
    }
}
