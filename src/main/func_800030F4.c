#include "common.h"

s32 func_80036CD0(s32 *, s32, s32);
s32 func_80036E00(s32 *, s32, s32);
extern s32 D_80060B00;
extern s32 D_80060B20;
extern s32 D_80060B3C;

void func_800030F4(void) {
    D_80060B3C = 0;
    func_80036E00(&D_80060B00, 0, 1);
    func_80036CD0(&D_80060B20, 0, 1);
}
