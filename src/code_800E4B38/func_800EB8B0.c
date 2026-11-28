#include "common.h"

extern u16 D_80159A18[];
extern s16 D_80159A30[];

void func_800EB8B0(u8 *arg0) {
    s32 i = 0;
    s32 neg = -1;
    u8 *a3 = (u8 *)D_80159A18;
    s32 *a2 = (s32 *)(a3 - 0x54);
    s32 *a1 = (s32 *)(a3 - 0x58);
    s32 off = 0;
    do {
        if (*(s16 *)((u8 *)D_80159A30 + off) != neg) {
            if (*a1 == *(s16 *)(arg0 + 0x9E)) *a1 = neg;
            if (*a2 == *(s16 *)(arg0 + 0x9E)) *a2 = neg;
            if (*a1 == neg && *a2 == *a1) {
                *(u16 *)a3 &= 0xFFFB;
            }
        }
        a3 += 0x358;
        a2 = (s32 *)((u8 *)a2 + 0x358);
        a1 = (s32 *)((u8 *)a1 + 0x358);
        i++;
        off += 0x358;
    } while (i < 4);
}
