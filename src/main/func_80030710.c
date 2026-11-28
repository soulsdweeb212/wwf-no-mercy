#include "common.h"

extern u8 D_800A8448[];
extern s32 D_800A8454;
s32 func_8002EDA0(void *, void *, s32);
s32 func_8003D530(void *, s32, s32);
typedef struct { u8 pad[2]; s8 f2; u8 pad2; s32 f4; s32 f8; s32 fC; s32 f10; } S370;

s32 func_80030710(void) {
    return *(volatile s32 *)0xA4500004;
}

s32 func_80030720(void) {
    return *(volatile s32 *)0xA450000C;
}

void func_80030370(S370 *arg0, s8 arg1, s32 arg2, s32 arg3) {
    func_8003D530(D_800A8448, D_800A8454 | 0x10000, 0xB4000000);
    arg0->f4 = arg3;
    arg0->f2 = arg1;
    arg0->f8 = arg2;
    arg0->fC = 0;
    arg0->f10 = 0x80;
    func_8002EDA0(D_800A8448, arg0, 1);
}
