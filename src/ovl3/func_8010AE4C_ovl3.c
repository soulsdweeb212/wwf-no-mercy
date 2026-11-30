#include "common.h"

s32 func_8010AE24_ovl3(s32);
void func_8000A830(s32, s32);
extern s32 D_800A8958[];

void func_8010AE4C_ovl3(s32 i) {
    func_8000A830(func_8010AE24_ovl3(i), D_800A8958[i]);
}
