#include "common.h"

s32 func_80003C94(void *, s32, void *);
s32 func_800063BC(void *, ...);
extern u8 D_8009FE70[];

void func_8013CAF0(s32 arg0, s32 arg1) {
    u8 sp10[256];
    u8 sp110[16];
    func_80003C94(sp110, arg1 & 0xFFFF, sp10);
    func_800063BC(D_8009FE70 + 8 + (arg0 << 6), sp10);
}
