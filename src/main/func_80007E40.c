#include "common.h"

extern u8 D_800457C0[];
extern u8 D_80067C60[];
extern u8 *D_8009EDD8;

s32 func_80007E40(u8 c, s32 unused) {
    u8 *p = D_800457C0;
    s32 i = 0;
    do {
        if (*p++ == c) return i;
        i++;
    } while (*p != 0);
    return 0;
}
