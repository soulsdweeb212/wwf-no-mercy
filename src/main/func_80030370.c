#include "common.h"

typedef struct { u8 p0[2]; s8 f2; u8 p3; s32 f4; s32 f8; s32 fC; s32 f10; } S30370;
extern u8 D_800A8448[];
extern s32 D_800A8454;
void func_8003D530();
void func_8002EDA0();

void func_80030370(S30370 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_8003D530(D_800A8448, D_800A8454 | 0x10000, 0xB4000000);
    arg0->f2 = arg1;
    arg0->f4 = arg3;
    arg0->f8 = arg2;
    arg0->fC = 0;
    arg0->f10 = 0x80;
    func_8002EDA0(D_800A8448, arg0, 1);
}
