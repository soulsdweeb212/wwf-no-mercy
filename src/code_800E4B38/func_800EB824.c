#include "common.h"

extern u16 D_80159A18[];
extern s16 D_80159A30[];
void func_800EB704();
s32 func_8012E0DC();
s32 func_8012E13C();
s32 func_8012E294();

void func_800EB948(u8 *arg0, s32 arg1) {
    if (arg1 != -1) {
        *(s32 *)(arg0 + 0x18) = arg1;
    } else {
        *(s32 *)(arg0 + 0x18) = *(s32 *)(arg0 + 0x18) + 1;
    }
    *(u16 *)(arg0 + 0x88) |= 1;
}

void func_800EB8B0(u8 *arg0) {
    s32 i;
    s32 off;
    u8 *a3 = (u8 *)D_80159A18;
    s32 *a2 = (s32 *)(a3 - 0x54);
    s32 *a1 = (s32 *)(a3 - 0x58);
    off = 0;
    for (i = 0; i < 4; i++) {
        if (*(s16 *)((u8 *)D_80159A30 + off) != -1) {
            if (*a1 == *(s16 *)(arg0 + 0x9E)) *a1 = -1;
            if (*a2 == *(s16 *)(arg0 + 0x9E)) *a2 = -1;
            if (*a1 == -1 && *a2 == *a1) {
                *(u16 *)a3 &= 0xFFFB;
            }
        }
        a3 += 0x358;
        a2 = (s32 *)((u8 *)a2 + 0x358);
        a1 = (s32 *)((u8 *)a1 + 0x358);
        off += 0x358;
    }
}

void func_800EB824(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    func_800EB704(arg0, arg1);
    func_800EB704(arg2, arg3);
    func_800EB8B0(arg0);
    func_800EB8B0(arg2);
    *(u16 *)(arg0 + 0x88) |= 4;
    *(s32 *)(arg0 + 0x30) = *(s16 *)(arg2 + 0x9E);
    *(s32 *)(arg0 + 0) = *(s16 *)(arg2 + 0x9E);
    *(s32 *)(arg0 + 8) = *(s16 *)(arg2 + 0x9E);
    *(s32 *)(arg2 + 8) = *(s16 *)(arg0 + 0x9E);
    *(s32 *)(arg2 + 0) = *(s16 *)(arg0 + 0x9E);
}

s32 func_800EBA84(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 t;
    s32 s;
    t = func_8012E294(arg1, *(s32 *)(arg0 + 0x10C));
    if (func_8012E0DC(t) < arg2) {
        *(s32 *)(arg0 + 0x10C) = arg1;
        *(u16 *)(arg0 + 0x8A) |= arg3;
        return 1;
    }
    s = arg2;
    if (t < 0) s = -arg2;
    *(s32 *)(arg0 + 0x10C) = func_8012E13C(*(s32 *)(arg0 + 0x10C), s);
    return 0;
}
