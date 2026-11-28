#include "common.h"

extern s16 D_8016B5A0[];
extern s16 D_8014521C[];
extern u8 *D_8016B8E8;
extern u8 *D_8015A6F0;
extern double D_8014EE38;
s32 func_8012E040();

s32 func_800F28E0(void) {
    s32 v = *(s16 *)(D_8015A6F0 + 0x4C);
    if (v >= 0xFB) v = 0xFA;
    if (v < 0x64) v = 0x64;
    return func_8012E040((s32)((f32)((f64)((f32)v * 0.004f) * D_8014EE38) * 10.0f)) != 0;
}

u32 func_800F0E78(s32 arg0, s16 arg1, s32 arg2, s32 arg3) {
    char pad[8];
    s16 *p;
    u32 n;
    s32 i;
    if (arg2 > 0x10) arg2 = 0x10;
    i = 0;
    n = 0;
    if (arg2 > 0) {
        p = D_8016B5A0 + (arg0 << 4);
        do {
            i++;
            n += *p == arg1;
            p++;
        } while (i < arg2);
    }
    if (arg3 == 0) return n;
    if (arg3 == 1) return n >> 31;
    return 0;
}

s32 func_800F0E0C(s32 arg0, s32 arg1) {
    char pad[8];
    s16 *p;
    s32 i;
    s32 key = arg0;
    if (arg1 > 10) arg1 = 10;
    i = 0;
    if (arg1 > 0) {
        p = D_8014521C + *(s16 *)(D_8016B8E8 + 0x9E) * 10;
        do {
            i++;
            if (*p == key) return 1;
            p++;
        } while (i < arg1);
    }
    return 0;
}
