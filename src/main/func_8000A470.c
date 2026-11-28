#include "common.h"

void func_80003C94(s32 *, s32, void *);
extern u16 D_80045980[];
extern u8 D_80065E60[];

s32 func_80009654(s32 a0, s32 a1);

void func_8000A470(s32 a0) {
    s32 sp10[4];
    if (a0 < 0) a0 = 0;
    func_80003C94(sp10, D_80045980[a0 % 10], D_80065E60);
}
