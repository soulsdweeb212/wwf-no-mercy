#include "common.h"

s32 func_8000A5C4();
s32 func_800DB698();
s32 func_800DB9A8();
extern s32 D_801520C0;

void func_800DBD10(void) {
    D_801520C0 = 0;
    func_800DB698();
    func_800DB9A8();
    func_8000A5C4();
}
