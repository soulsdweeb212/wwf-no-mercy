#include "common.h"

s32 func_800030D8();
s32 func_800030F4();
s32 func_800119A4();
s32 func_8001692C(s32);
s32 func_80016B94();
s32 func_80017C64(s32, s32, s32);
s32 func_800DA0B0_ovl1();
s32 func_800DA2EC_ovl1();
s32 func_800DA388_ovl1();
s32 func_800DAAE8_ovl1();

void func_800D997C_ovl1(void) {
    func_800119A4();
    func_80017C64(-1, 0, 0);
    func_800030F4();
    func_800DA0B0_ovl1();
    func_8001692C(1);
    func_800DA2EC_ovl1();
    func_800030F4();
    do {

    } while (func_800DAAE8_ovl1() == 0);
    func_800030D8();
    func_800030F4();
    func_800DA388_ovl1();
    func_800030F4();
    func_80016B94();
}
