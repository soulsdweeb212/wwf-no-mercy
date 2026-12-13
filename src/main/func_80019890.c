#include "common.h"

extern s8 D_8004FCFC[];
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_80003BD0(void *, u32);
s32 func_800007D4(s32);
void func_80003C94(void *, u32, s32);
s32 func_800196F0(s32, s32, void *, void *);
void func_8000093C(s32);
#endif

#ifdef TARGET_PC
/* PC: the same steps with the descriptor as port.h's ResDesc and the block as an address. The N64 code keeps the
 * descriptor, func_800196F0's two results and func_80003C94's result in one u16 array. */
u8 func_80019890(s32 arg0, s16 *arg1, s8 *arg2, u16 *arg3, u32 arg4) {
    ResDesc desc;
    u16 a[4] = {0};
    u16 b[4] = {0};
    u32 i;
    s32 ret = 0;
    void *h;

    (void)arg0;
    while (*arg2 != 0) {
        if (*arg1 != 0 && D_8004FCFC[*arg2] != 0) {
            func_80003BD0(&desc, *arg1);
            h = func_800007D4(desc.size);
            func_80003C94(*arg1, h);
            ret |= func_800196F0(h, 0, a, b);
            func_8000093C(h);
        }
        arg2++;
        arg1 += 2;
    }
    for (i = 0; i < arg4; i++) {
        arg3[i] = a[i];
    }
    return ret;
}
#else
u8 func_80019890(s32 arg0, s16 *arg1, s8 *arg2, u16 *arg3, u32 arg4) {
    u16 sp10[0x1C];
    u32 i;
    s32 ret;
    s32 h;

    for (i = 0; i < 2; i++) {
        sp10[8 + i] = 0;
        sp10[12 + i] = 0;
    }
    ret = 0;
    while (*arg2 != 0) {
        if (*arg1 != 0 && D_8004FCFC[*arg2] != 0) {
            func_80003BD0(sp10, (u16)*arg1);
            h = func_800007D4(*(s32 *)&sp10[4]);
            func_80003C94(&sp10[0x10], *(u16 *)arg1, h);
            ret |= func_800196F0(h, 0, &sp10[12], &sp10[8]);
            func_8000093C(h);
        }
        arg2++;
        arg1 += 2;
    }
    i = 0;
    if (arg4 != 0) {
        u16 *p = arg3;
        u16 *q = sp10;
        do {
            *p = q[12];
            q++;
            i++;
            p++;
        } while (i < arg4);
    }
    return ret;
}
#endif
