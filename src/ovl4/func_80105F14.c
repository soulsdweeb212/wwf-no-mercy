#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
void func_800FCEB4(s32, ...);
#endif
extern void *D_8015A6F0;
extern s16 D_80145EF0[];
extern s8 D_8016B590;
extern s8 D_8016B9E1;

s32 func_80105F14(void) {
    s32 k;
    s32 base = F(D_8015A6F0, s32, 0x20);
    if (!func_8012E040(base + F(D_8015A6F0, s16, 0x3E))) return 0;
    k = F(D_8015A6F0, s32, 0x48);
    if (k != 8) {
        if (k != 0xB) return 0;
        if (func_8012E040(D_80145EF0[D_8016B9E1])) func_800FCEB4(0x2A);
        else func_800FCEB4(0x15);
    } else {
        if (func_8012E040(D_80145EF0[D_8016B590])) func_800FCEB4(0x2F);
        else func_800FCEB4(0x2E);
    }
    return 1;
}
