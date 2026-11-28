#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
s32 func_8012E040(s32);
void func_800FCEB4(s32, ...);
s32 func_801043B4();
extern void *D_80159618;
extern void *D_8015A6F0;
extern s16 D_80145EF0[];
extern s8 D_8016B590;
extern s8 D_8016B9E1;

s32 func_80104B2C(void) {
    s32 r = 0;
    s32 k = F(D_8015A6F0, s32, 0x48);
    if (k != 8) {
        if (k < 8) return 0;
        if (k >= 0x1B) return r;
        if (k < 0x19) return 0;
    }
    if (func_8012E040(F(D_8015A6F0, s32, 0x20))) {
        r = F(D_80159618, u8, 0x2F0) - F(D_80159618, s16, 0xA4);
        r = r & (~r >> 31);
    }
    return r;
}

void func_80104428(void) {
    s32 s = F(D_8015A6F0, s32, 4);
    switch (s) {
    case 0:
        F(D_8015A6F0, s32, 0x18) = func_801043B4();
        F(D_8015A6F0, s32, 4) = F(D_8015A6F0, s32, 4) + 1;
        return;
    case 1: {
        s32 t = F(D_8015A6F0, s32, 0x18) - 1;
        F(D_8015A6F0, s32, 0x18) = t;
        if (t <= 0) {
            F(D_8015A6F0, u16, 0xC) = 0x8000;
            func_800FCEB4(1);
            F(D_8015A6F0, s32, 4) = s;
        }
        return;
    }
    }
}

s32 func_80105F14(void) {
    s32 k;
    if (!func_8012E040(F(D_8015A6F0, s32, 0x20) + F(D_8015A6F0, s16, 0x3E))) return 0;
    k = F(D_8015A6F0, s32, 0x48);
    if (k != 8) {
        if (k != 0xB) return 0;
        func_800FCEB4(func_8012E040(D_80145EF0[D_8016B9E1]) ? 0x2A : 0x15);
    } else {
        func_800FCEB4(func_8012E040(D_80145EF0[D_8016B590]) ? 0x2F : 0x2E);
    }
    return 1;
}
