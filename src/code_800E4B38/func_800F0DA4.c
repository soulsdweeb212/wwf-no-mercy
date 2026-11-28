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



