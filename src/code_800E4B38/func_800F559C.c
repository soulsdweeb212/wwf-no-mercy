#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern void *D_8015A6F0;
extern void *D_8016B8E8;
extern s32 D_80097EC0;
extern s32 func_800F4BAC(void);
extern s32 func_800F51E4(void);
extern s32 func_800F5614(void);
extern s32 func_800F5770(void);
extern s32 func_800F5E5C(void);

s32 func_800F4B30(void) {
    if (func_800F4BAC()) return 1;
    if (func_800F51E4()) return 1;
    if (func_800F5614() && func_800F5770()) return 1;
    if (!(D_80097EC0 & 0x8000)) return 0;
    if (func_800F5E5C()) return 1;
    return 0;
}

void func_800F559C(void) {
    switch (F(D_8016B8E8, s32, 0x14)) {
    case 0x4F:
        if (F(D_8016B8E8, s32, 0x18) == 2) goto set;
        break;
    case 10:
        if (F(D_8016B8E8, u8, 0xF4) & 2) goto set;
        break;
    case 1:
set:
        F(D_8015A6F0, s16, 0xE) = 1;
        break;
    }
}
