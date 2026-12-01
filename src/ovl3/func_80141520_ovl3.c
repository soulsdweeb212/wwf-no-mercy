#include "common.h"

s32 func_80018210(s32);
void func_80018218(void);
s32 func_80018240(void);
void func_80018248(void);
extern s32 D_80158330;

s32 func_80141520_ovl3(s32 arg0) {
    if (arg0 == 0) {
        if (D_80158330 >= 0) {
            if (D_80158330 > 0) {
                func_80018248();
                D_80158330 = 0;
            }
            if (func_80018210(2) != 0) {
                D_80158330 = -1;
            }
        }
    } else if (D_80158330 <= 0) {
        if (D_80158330 < 0) {
            func_80018218();
            D_80158330 = 0;
        }
        if (func_80018240() != 0) {
            D_80158330 = 1;
        }
    }
    return D_80158330;
}
