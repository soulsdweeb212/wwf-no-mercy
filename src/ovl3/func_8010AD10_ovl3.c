#include "common.h"

extern s32 D_800A9478;

u8 func_8010AD10_ovl3(s32 arg0) {
    return *(((s8 *)&D_800A9478 + 0x12B) + (arg0 * 0xC));
}
