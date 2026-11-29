#include "common.h"

s32 func_80003C94(void *, s32, void *);
s32 func_800063BC(void *, ...);
s32 func_8013CBAC(s32, void *, s32);
extern u8 D_8009FE70[];

void func_8013CAE4(s32 arg0, s32 arg1);

void func_8013CB38(s32 arg0);

void func_8013CB60(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp10[256];
    u8 sp110[16];
    func_80003C94(sp110, arg1 & 0xFFFF, sp10);
    func_8013CBAC(arg0, sp10, arg2);
}
