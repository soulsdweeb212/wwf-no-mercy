#include "common.h"

s32 func_80003C94(void *, s32, void *);
s32 func_800063BC(void *, ...);
s32 func_8013CBAC(s32, void *, s32);
extern u8 D_8009FE70[];

void func_8013CAE4(s32 arg0, s32 arg1);

void func_8013CB38(s32 arg0) {
    func_800063BC(D_8009FE70 + 8 + (arg0 << 6));
}

