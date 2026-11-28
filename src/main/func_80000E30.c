#include "common.h"

extern s32 D_8005D410;
extern u16 D_8005D8D4;
s32 func_8002E980(s32);
void func_80036E00(s32, void *, s32);
s32 func_800D9960();
void func_8000062C(s32, s32, s32);
void osInvalDCache(s32, s32);
void func_800343C0(s32, s32);
void bzero(s32, s32);

s32 *func_80000E30(void) {
    return &D_8005D410;
}

void func_80000D38(char *arg0, s32 *arg1, s32 arg2) {
    s32 prev = func_8002E980(1);
    arg1[1] = arg2;
    arg1[0] = *(s32 *)(arg0 + 0x260);
    *(s32 **)(arg0 + 0x260) = arg1;
    if (D_8005D8D4 != 0) {
        func_80036E00(arg2, arg0 + 0x20, 0);
    }
    func_8002E980(prev);
}

void func_800007AC(s32 a, s32 b, s32 c, s32 d) {
    func_800D9960();
}

void func_8000073C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 d = a1 - a0;
    func_800343C0(a3, a4 - a3);
    osInvalDCache(a5, a6 - a5);
    func_8000062C(a0, a2, d);
    bzero(a7, a8 - a7);
}
