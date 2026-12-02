#include "common.h"

s32 func_80030730(s32);
s32 func_80037520(s32 *, s32, s32 *, s32, s32 *, s32);
s32 func_800376E0(s32 *);
s32 __osInitialize_common();
extern s32 D_80056670;
extern s32 D_80057020;
extern s32 func_800004D0;

void main(s32 arg0) {
    __osInitialize_common();
    func_80030730(0x7080);
    func_80037520(&D_80056670, 1, &func_800004D0, arg0, &D_80057020, 8);
    func_800376E0(&D_80056670);
}
