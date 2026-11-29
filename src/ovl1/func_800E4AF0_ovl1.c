#include "common.h"

s32 func_800E4AF0_ovl1(u8 *p, s32 n) {
    u8 pad[1];
    s32 i;
    s32 h = 0;
    for (i = 0; i < n; i++) {
        h += (*p++ << (i & 0xF)) + i;
    }
    return h;
}
