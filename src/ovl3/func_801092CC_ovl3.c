#include "common.h"

s32 func_80109238_ovl3(void *);
s32 func_8010ABD8_ovl3(s32, s32, s32);
extern s32 D_800A9478;

void func_801092CC_ovl3(void) {
    s32 i;
    void *entry;

    i = 1;
    entry = ((s8 *)&D_800A9478 + 0x138);
    do {
        func_8010ABD8_ovl3(i, -1, -1);
        func_80109238_ovl3(entry);
        i += 1;
        entry += 0xC;
    } while (i < 0x32);
}
