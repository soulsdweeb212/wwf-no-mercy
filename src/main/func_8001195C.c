#include "common.h"

extern s16 D_80069F24;
extern s16 D_80069F26;
extern s32 D_80047FF4;
extern void *D_8006A220;
extern u8 *D_8006A224;
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
extern s32 func_8000062C(s32, void *, s32);
extern void *func_800007D4(s32);
extern s32 func_8000093C(void *);
extern s32 func_80003BD0(s32 *, s32);
extern s32 func_80003C94(s32 *, s32, void *);
#endif

s16 func_8001195C(s16 a) {
    return *(s16 *)((char *)&D_80069F24 + a * 0xC0);
}



