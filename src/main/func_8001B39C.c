#include "common.h"

s32 func_8001C484();
s32 func_80020940();
s32 func_800230E4();
extern s8 D_8007D796;
extern s8 D_8007D797;

void func_8001B39C(void) {
    if (D_8007D796 != 0) {
        func_8001C484();
    }
    if (D_8007D797 != 0) {
        func_80020940();
    }
    func_800230E4();
}
