#include "common.h"

extern s32 D_800A4038;
extern s32 D_800A8958;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801064B0[4] and D_80106660[4] */
extern s32 D_801064B0;
extern s32 D_80106660;
#endif

void func_80108970_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    s32 to;
    s32 from;

    from = arg1 * 4;
    to = arg0 * 4;
    *(s32 *)((u8 *)&D_801064B0 + to) = *(s32 *)((u8 *)&D_800A4038 + from);
    *(s32 *)((u8 *)&D_80106660 + to) = (*(s32 *)((u8 *)&D_800A8958 + from) & 3) | arg2;
}
