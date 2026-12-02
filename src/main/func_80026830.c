#include "common.h"

s32 func_80037520(s32 *, s32, s32 *, s32, s32 *, s32);
s32 func_800376E0(s32 *);
extern s32 D_80089040;
extern s32 D_8008D1F0;
extern s32 func_80026888;

void func_80026830(s32 arg0) {
    func_80037520(&D_80089040, 6, &func_80026888, arg0, &D_8008D1F0, 8);
    func_800376E0(&D_80089040);
}
