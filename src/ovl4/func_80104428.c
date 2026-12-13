#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
void func_800FCEB4(s32, ...);
#endif
s32 func_801043B4();
extern void *D_80159618;
extern void *D_8015A6F0;
extern s16 D_80145EF0[];
extern s8 D_8016B590;
extern s8 D_8016B9E1;

s32 func_80104B2C(void);

void func_80104428(void) {
    s32 s = F(D_8015A6F0, s32, 4);
    switch (s) {
    case 0:
        F(D_8015A6F0, s32, 0x18) = func_801043B4();
        F(D_8015A6F0, s32, 4) = F(D_8015A6F0, s32, 4) + 1;
        return;
    case 1: {
        s32 t = F(D_8015A6F0, s32, 0x18) - 1;
        F(D_8015A6F0, s32, 0x18) = t;
        if (t <= 0) {
            F(D_8015A6F0, u16, 0xC) = 0x8000;
            func_800FCEB4(1);
            F(D_8015A6F0, s32, 4) = s;
        }
        return;
    }
    }
}

