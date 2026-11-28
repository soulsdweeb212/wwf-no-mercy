#include "common.h"

s32 func_8003E2F0(void) {
    return *(volatile s32 *)0xA4040010;
}

void func_8003E300(s32 a) {
    *(volatile s32 *)0xA4040010 = a;
}

s32 func_8003E2D0(void) {
    return (*(volatile s32 *)0xA4040010 & 0x1C) != 0;
}
