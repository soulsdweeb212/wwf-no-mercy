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

void func_800F0DA4(s32 arg0);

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


