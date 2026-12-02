#include "common.h"

s32 func_8002A688(s32);
s32 func_8002AD70(s32);
extern s32 D_80053410;
extern s32 D_80053414;
extern s32 D_800A9958;

void func_8002A620(s32 arg0, s32 arg1) {
    if (D_80053410 == 0) {
        D_80053410 = arg0;
        if (D_80053414 == 0) {
            func_8002AD70(arg1);
            D_800A9958 = D_80053410;
            D_80053414 = D_80053410;
            func_8002A688(arg1);
        }
    }
}
