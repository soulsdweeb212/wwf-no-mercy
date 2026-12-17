#include "common.h"

extern s32 D_800A84F0;

s8 func_8010A05C_ovl3(s32 arg0) {
    return *(((s8 *)&D_800A84F0 + 0xA) + (arg0 * 8));
}
