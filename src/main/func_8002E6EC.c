#include "common.h"

s32 func_80033AFC(s32, s32);
s32 func_80033B1C();
extern s32 D_80053414;

void func_8002E6EC(s32 arg0) {
    func_80033B1C();
    func_80033AFC(arg0, D_80053414 + 0x14);
}
