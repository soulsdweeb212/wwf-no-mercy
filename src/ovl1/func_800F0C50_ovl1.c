#include "common.h"

u8 *func_800F0B4C_ovl1(s32);

u8 func_800F0C50_ovl1(s32 arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 *p;
    u8 *row;
    u8 ret;
    u8 c;
    u32 v;
    s32 y;
    s32 off;
    s32 x;
    s32 i;

    p = func_800F0B4C_ovl1(arg0 & 0xFF);
    ret = *p;
    for (y = 0, off = 0; y < 0x18; y++, off += arg3) {
        row = arg1 + off / 2;
        x = arg2;
        for (i = 0; i < 0xC; i++, x += 2, p++) {
            if ((y == 0) & (i == 0)) {
                continue;
            }
            c = *p;
            v = c;
            if (v == 0) {
                continue;
            }
            if (x & 1) {
                row[x >> 1] |= v >> 4;
                row[(x + 1) >> 1] |= (*p & 0xF) << 4;
            } else {
                row[x >> 1] = c;
            }
        }
    }
    return ret;
}
