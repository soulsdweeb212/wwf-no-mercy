#include "common.h"

void bcopy(void *, void *, s32);

void func_800E2A7C_ovl1(u8 *arg0, u8 *arg1) {
    bcopy(arg0, arg1, 0xB8);
    bcopy(arg0 + 0xB8, arg1 + 0xB8, 0x20);
}
