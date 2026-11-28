#include "common.h"

extern s16 D_80154632;
extern s16 D_80154634;
void func_800DDA6C();

void func_800E1454(s16 arg0, s16 arg1) {
    if (arg0 == 9) {
        D_80154632 = arg1;
        if ((arg1 << 0x10) > 0) {
            func_800DDA6C();
        } else {
            D_80154634 = -1;
        }
    }
}

void func_800E1540(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    s32 w = 1 << arg0[6];
    s32 h = 1 << arg0[7];
    u8 *p;
    s32 mask;
    s32 val;
    if (((arg1 >> 31) | (w < (s32)arg1)) == 0 && ((arg2 >> 31) | (h < (s32)arg2)) == 0 && *(u16 *)(arg0 + 2) != 0x100) {
        mask = 0xF;
        val = arg3 & 0xF;
        p = arg0 + 8 + ((s32)(arg2 * w + arg1) / 2);
        arg3 = val;
        if (!(arg1 & 1)) {
            mask = 0xF0;
            val = arg3 << 4;
        }
        *p = (*p & ~mask) | val;
    }
}

s32 func_800E15E0(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p = arg0 + 4;
    s32 v = arg2 * 0xA0 + arg1;
    if (v < 0) v += 7;
    return p[v >> 3] & (0x80 >> (arg1 & 7));
}
