#include "common.h"

extern s8 D_80144C1C[];

u8 func_800DC52C(void *arg0) {
    s32 best = 0;
    u8 bestIdx = 0;
    u16 *p = *(u16 **)((s8 *)arg0 + 0x24);
    u32 i;
    u32 j;
    s32 v;
    s32 t;
    s32 x;
    for (i = 0; i < 16; i++) {
        u16 w = *p++;
        x = w & 0xFFFF;
        if (x != 0xFFFF) {
            j = 0;
            v = x;
            for (; j < 3; j++) {
                t = (v >> *(s8 *)((u32)D_80144C1C + j)) & 0x1F;
                if (best < t) {
                    best = t;
                    bestIdx = j;
                }
            }
        }
    }
    return bestIdx;
}
