#include "common.h"

s32 func_8000093C(s32);
s32 func_8000B250();
extern s32 D_80047EA0;

void func_8000B1C4(void) {
    if (D_80047EA0 != 0) {
        func_8000093C(D_80047EA0);
        D_80047EA0 = 0;
    }
    func_8000B250();
}
