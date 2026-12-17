#include "common.h"

s32 func_800E2838_ovl1(s32, void *);
extern s32 D_800A9FD4;
extern s32 D_800F6134;

void func_800E39C0_ovl1(void) {
    func_800E2838_ovl1(D_800F6134 + 0x6F94, ((s8 *)&D_800A9FD4 + 0x70));
}
