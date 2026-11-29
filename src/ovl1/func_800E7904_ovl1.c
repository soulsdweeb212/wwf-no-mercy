#include "common.h"

void bzero(void *, s32);
void func_800E77D8_ovl1(void *, s32, s32);

/* Clears the 0x160 bytes at arg0, then fills them in with func_800E77D8_ovl1. */
void func_800E7904_ovl1(void *arg0, s32 arg1) {
    bzero(arg0, 0x160);
    func_800E77D8_ovl1(arg0, arg1, 0);
}
