#include "common.h"

s32 func_80036CD0(s32 *, s32, s32);
s32 func_80036E00(s32 *, s32, s32);
extern s32 D_80060B00;
extern s32 D_80060B20;
extern s32 D_80060B3C;

void func_80003050(s32 arg0) {
    D_80060B3C = arg0;
    func_80036E00(&D_80060B00, 0, 1);
    func_80036CD0(&D_80060B20, 0, 1);
}
