#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_801531A4, the record that has all its fields */
extern s16 D_801531A4;
extern s16 D_801531A6;
extern s16 D_801531A8;
extern s16 D_801531AA;
extern s32 D_801531AC;
#endif
extern s8 D_801531B0;
extern s16 D_801532B0;
extern s16 D_801532B2;

void func_800DB954(void) {
#ifdef TARGET_PC
    D_801531A4.scale = 1;
    D_801531A4.x = 0xF0;
    D_801531A4.y = 0x8C;
    D_801531A4.id = -1;
    D_801531A4.tex = 0;
#else
    D_801531A6 = 1;
    D_801531A8 = 0xF0;
    D_801531AA = 0x8C;
    D_801531A4 = -1;
    D_801531AC = 0;
#endif
    D_801531B0 = 0;
    D_801532B2 = -1;
    D_801532B0 = 0;
}
