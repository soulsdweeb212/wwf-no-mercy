#include "common.h"

extern s32 func_80007E40(u8);
extern u8 D_80045880[], D_800458C0[], D_80064260[], D_80065060[], D_80065E60[];

s32 func_80008630(s32 c) {
    u8 d = c;
    if ((u8)(c - 0x30) < 10) return d - 0x30;
    if ((u8)(c - 0x61) < 26) return d - 0x57;
    if ((u8)(c - 0x41) < 26) return d - 0x37;
    return 0;
}

