#include "common.h"

extern u8 D_800A8448[];
extern s32 D_800A8454;
s32 func_8002EDA0(void *, void *, s32);
s32 func_8003D530(void *, s32, s32);
typedef struct { u8 pad[2]; s8 f2; u8 pad2; s32 f4; s32 f8; s32 fC; s32 f10; } S370;

s32 func_80030710(void);

s32 func_80030720(void) {
    return *(volatile s32 *)0xA450000C;
}

