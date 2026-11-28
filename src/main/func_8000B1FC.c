#include "common.h"

extern s32 D_80047EA0;
extern s32 D_80047EA4;
extern s32 D_80047E90;
extern s32 D_80047E94;
extern s32 D_80047E98;
extern s32 D_80047E9C;
extern char D_80069670[];
extern char D_800696C0[];
void func_80003BD0(s32 *, s32);
s32 func_800007D4(s32);
void func_80003C94(s32 *, s32, s32);

void func_8000B1FC(void) {
    s32 a[4];
    s32 b[4];
    s32 v;
    if (D_80047EA4 == 0) {
        func_80003BD0(a, 2);
        v = func_800007D4(a[2]);
        D_80047EA4 = v;
        if (v != 0) {
            func_80003C94(b, 2, v);
        }
    }
}

void func_8000B168(void) {
    s32 a[4];
    s32 b[4];
    s32 v;
    if (D_80047EA0 == 0) {
        func_80003BD0(a, 1);
        v = func_800007D4(a[2]);
        D_80047EA0 = v;
        if (v != 0) {
            func_80003C94(b, 1, v);
        }
    }
    func_8000B1FC();
}

char *func_8000B4B8(s32 a, s32 b) {
    if ((u32)(a - 0x54) < 0x12 && D_80047E98 != 0) {
        return (char *)D_80047E98 + ((a - 0x54) * 4 + (b & 3)) * 78;
    }
    if (D_80047E90 == 0 || a < 1 || a >= 0x55) {
        return D_80069670;
    }
    return (char *)D_80047E90 + (a * 4 + (b & 3)) * 78;
}

char *func_8000B560(s32 a) {
    if ((u32)(a - 0x54) < 0x12 && D_80047E9C != 0) {
        return (char *)D_80047E9C + (a * 216 - 0x46E0);
    }
    if (D_80047E94 == 0 || a < 1 || a >= 0x55) {
        return D_800696C0;
    }
    return (char *)D_80047E94 + a * 216;
}
