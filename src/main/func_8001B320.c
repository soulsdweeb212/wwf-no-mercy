#include "common.h"

s32 func_8001BDDC();
s32 func_8001EB04();
s32 func_8001FFA8();
s32 func_80022CEC();
extern u8 D_80097FD8;
extern s16 D_800A8968;

void func_8001B320(void) {
    if (((D_800A8968 >= 0xA) & (D_800A8968 != 0x1E)) && ((D_80097FD8 != 3) || ((func_8001EB04() << 0x10) == 0))) {
        func_8001FFA8();
        return;
    }
    func_80022CEC();
    func_8001BDDC();
}
