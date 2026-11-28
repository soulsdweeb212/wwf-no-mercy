#include "common.h"

extern u8 D_80159990[];
extern s32 D_80097EC0;
extern s32 D_800A9950;
s32 func_800EBBF4();

s32 func_800ED8F8(s32 a) {
    return *(s32 *)(D_80159990 + a * 0x358 + 8);
}



