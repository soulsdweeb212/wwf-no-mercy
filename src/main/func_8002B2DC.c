#include "common.h"

s32 func_80000D38(s32, s32, s32);
s32 func_8002B78C(s32);
s32 func_80036B60(s32, s32, s32);
extern s32 D_8008D320;
extern s32 D_8008D324;

void func_8002B2DC(void) {
    s32 temp_v0;

    temp_v0 = func_8002B78C(0x58);
    D_8008D324 = temp_v0;
    func_80036B60(temp_v0 + 8, temp_v0 + 0x20, 4);
    func_80036B60(D_8008D324 + 0x30, D_8008D324 + 0x48, 4);
    func_80000D38(D_8008D320, D_8008D324, D_8008D324 + 8);
}
