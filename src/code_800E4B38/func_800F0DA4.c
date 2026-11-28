#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern s16 D_8014521C[];
extern s32 *D_8015A6F0;
extern u8 D_80145210[];
extern void *D_8016B8E8;
extern s32 D_80097EC0;
extern s32 func_800F4BAC(void);
extern s32 func_800F51E4(void);
extern s32 func_800F5614(void);
extern s32 func_800F5770(void);
extern s32 func_800F5E5C(void);

void func_800F0DA4(s32 arg0) {
    s16 *p = D_8014521C + arg0 * 10;
    s32 i;
    if (*D_8015A6F0 != 0 && *D_8015A6F0 != *p) {
        for (i = 9; i > 0; i--) {
            p[i] = p[i - 1];
        }
        *p = *D_8015A6F0;
    }
}

void func_800F0D04(s32 arg0) {
    u8 *p = D_80145210 + arg0 * 3;
    if ((F(D_8016B8E8, u16, 0x82) & 4) && !(F(D_8016B8E8, u16, 0x94) & 1)) {
        p[2]++;
        if ((s8)p[2] >= 0x1E) {
            p[2] = 0;
            p[1]++;
        }
        if ((s8)p[1] >= 0x3C) {
            p[1] = 0;
            p[0]++;
        }
    } else {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
    }
}

s32 func_800F4B30(void) {
    if (func_800F4BAC()) return 1;
    if (func_800F51E4()) return 1;
    if (func_800F5614() && func_800F5770()) return 1;
    if (D_80097EC0 & 0x8000) {
        if (func_800F5E5C()) return 1;
        return 0;
    }
    return 0;
}

void func_800F559C(void) {
    switch (F(D_8016B8E8, s32, 0x14)) {
    case 0x4F:
        if (F(D_8016B8E8, s32, 0x18) != 2) return;
    case 1:
set:
        F(D_8015A6F0, s16, 0xE) = 1;
        return;
    case 10:
        if (F(D_8016B8E8, u8, 0xF4) & 2) goto set;
        break;
    }
}
