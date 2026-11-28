#include "common.h"

extern void func_8012ECA0(void *a, void *b, void *c);
extern void func_80131BD0(void *a, void *b);
extern s32 func_8012E0DC(s32);
extern s32 func_8012E294(s32);
extern void func_800EB824(void *a, void *b, void *c);

void func_800EBBB4(u8 *arg0) {
    s32 sp10;
    s32 sp14;
    func_8012ECA0(arg0 + 0xFC, arg0 + 0x120, &sp10);
    sp14 = 0;
    func_80131BD0(arg0, &sp10);
}

void func_800EBB28(u8 *arg0, void *arg1, void *arg2, s32 arg3) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    func_8012ECA0(arg1, arg2, &sp10);
    if (arg3 != 0) {
        f32 d = (f32) arg3;
        sp10 /= d;
        sp14 /= d;
        sp18 /= d;
    }
    *(f32 *)(arg0 + 0x288) = sp10;
    *(f32 *)(arg0 + 0x28C) = sp14;
    *(f32 *)(arg0 + 0x290) = sp18;
}

s32 func_800EBCA8(u8 *arg0) {
    s32 t;
    s32 v;
    t = func_8012E294(*(s32 *)(arg0 + 0x10C));
    v = 2;
    if (func_8012E0DC(t) < 0x601) {
        v = 0;
        if (func_8012E0DC(t) >= 0x200) {
            v = (((s32)~t >> 31) & 3) | 1;
        }
    }
    if (*(u16 *)(arg0 + 0x8A) & 1) {
        v = (v + 2) & 3;
    }
    return v;
}

void func_800EB7DC(u8 *arg0, void *arg1, u8 *arg2) {
    func_800EB824(arg0, arg1, arg2);
    *(u16 *)(arg0 + 0x88) |= 1;
    *(u16 *)(arg2 + 0x88) |= 1;
}
