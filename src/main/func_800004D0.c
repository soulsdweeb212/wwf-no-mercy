#include "common.h"

s32 func_8000071C(s32);
s32 func_80000A90(s32 *, s32 *, s32, s32, s32);
s32 func_80026830(s32);
s32 func_80026BE0();
s32 func_8002EA20(s32, s32 *, s32 *, s32);
s32 func_80036110();
s32 func_80037610(s32, s32);
extern s32 D_80000300;
extern s32 D_80057020;
extern s32 D_800570E0;
extern s32 D_8005711C;
extern s32 D_80057188;
extern s32 D_80059410;

void func_800004D0(s32 arg0) {
    s32 var_a3;

    func_8002EA20(0x96, &D_800570E0, &D_80057020, 0x30);
    func_80026BE0();
    D_8005711C = 0;
    func_8000071C(1);
    if (D_80000300 == 1) {
        var_a3 = 2;
    } else {
        var_a3 = 0x2C;
        if (D_80000300 == 2) {
            var_a3 = 0x1E;
        }
    }
    func_80000A90(&D_80057188, &D_80059410, 0x78, var_a3, 1);
    func_80026830(arg0);
    func_80037610(0, 0);
loop_5:
    func_80036110();
    goto loop_5;
}
