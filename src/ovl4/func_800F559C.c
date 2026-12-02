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

s32 func_800F4B30(void);

void func_800F559C(void) {
    switch (F(D_8016B8E8, s32, 0x14)) {
    case 0x4F:
        if (F(D_8016B8E8, s32, 0x18) == 2) {
            F(D_8015A6F0, s16, 0xE) = 1;
        }
        break;
    case 10:
        if (F(D_8016B8E8, u8, 0xF4) & 2) {
            F(D_8015A6F0, s16, 0xE) = 1;
        }
        break;
    case 1:
        F(D_8015A6F0, s16, 0xE) = 1;
        break;
    }
}
