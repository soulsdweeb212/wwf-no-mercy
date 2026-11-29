#include "common.h"

u64 func_80037890(void);
extern u64 D_800F2960;

void func_800DA494_ovl1(void) {
    D_800F2960 = func_80037890() * 64 / 3000;
}
