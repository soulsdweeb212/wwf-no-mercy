#include "common.h"

extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern void func_8001AC44(s32, void *);
extern s32 D_80047E90;
extern u8 D_80097FE0[];
extern u8 D_80097FE2[];
extern u8 func_800F4BAC[];

s8 func_8000AB9C(void);

s32 func_8000AB64(void) {
    return *(s32 *)(func_800F4BAC + 0x528 + func_8000B530()[0x4B] * 12);
}


