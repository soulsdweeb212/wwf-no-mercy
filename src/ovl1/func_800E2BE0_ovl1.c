#include "common.h"

s32 func_800E2B0C_ovl1(void *);
extern s32 D_800A875C;

void func_800E2BE0_ovl1(s32 arg0) {
    func_800E2B0C_ovl1((arg0 * 9) + (((s8 *)&D_800A875C + 4)));
}
