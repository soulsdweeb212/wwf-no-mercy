#include "common.h"

extern s16 D_801531A4;
extern s16 D_801531A6;
extern s16 D_801531A8;
extern s16 D_801531AA;
#ifdef TARGET_PC /* on PC, a pointer: it holds an address */
extern void *D_801531AC;
#else
extern s32 D_801531AC;
#endif
extern s8 D_801531B0;
extern s16 D_801532B0;
extern s16 D_801532B2;

void func_800DB954(void) {
    D_801531A6 = 1;
    D_801531A8 = 0xF0;
    D_801531AA = 0x8C;
    D_801531A4 = -1;
    D_801531AC = 0;
    D_801531B0 = 0;
    D_801532B2 = -1;
    D_801532B0 = 0;
}
