#include "common.h"

extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
extern u8 D_80097FE0[];
extern u8 func_800F4BAC[];

s32 func_8000AAF4(void) {
    if (D_80047E90 != 0) {
        return *(s16 *)(func_800F4BAC + 0x524 + func_8000B530()[0x4B] * 12);
    }
    return *(s8 *)(D_80097FE0 + func_8000A690() * 0x114);
}
