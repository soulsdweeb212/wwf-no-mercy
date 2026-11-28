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

void func_8000B1FC(void);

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


