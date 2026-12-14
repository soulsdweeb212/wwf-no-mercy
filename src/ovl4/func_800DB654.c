#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80153194, the record that has all its fields */
extern s16 D_80153194;
extern s16 D_80153196;
extern s16 D_80153198;
extern s16 D_8015319A;
extern s32 D_8015319C;
#endif
extern s16 D_801531A0;

void func_800DB654(void) {
    D_801531A0 = -1;
#ifdef TARGET_PC
    D_80153194.id = -1;
    D_80153194.scale = 1;
    D_80153194.x = 0xF0;
    D_80153194.y = 0xB4;
    D_80153194.tex = 0;
#else
    D_80153194 = -1;
    D_80153196 = 1;
    D_80153198 = 0xF0;
    D_8015319A = 0xB4;
    D_8015319C = 0;
#endif
}
