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

void func_801047C4(void) {
    switch (F(D_8015A6F0, s32, 4)) {
    case 0:
        F(D_8015A6F0, s16, 0xC) = 0x10;
        F(D_8015A6F0, s32, 4) = F(D_8015A6F0, s32, 4) + 1;
        return;
    case 1:
        if (F(D_8015A6F0, s32, 0x24) == 0xE && F(D_8015A6F0, s16, 0x56) == F(D_80159618, s32, 0x14) &&
            (F(D_80159618, u8, 0x2EC) - 3) >= F(D_80159618, s16, 0xA4)) {
            F(D_8015A6F0, s16, 0xC) = 0x10;
            return;
        }
        func_800FCEB4(0);
        return;
    }
}


