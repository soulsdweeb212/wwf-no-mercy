#include "common.h"

#ifndef TARGET_PC /* on PC, the word at D_8008F99C + 0xC4 is the variable D_8008FA60 (below) */
typedef struct { u8 pad0[0xC4]; s32 unkC4; } S8008F99C;
#endif
typedef struct { u8 pad0[0x70]; s32 unk70[4]; } S800A5FB8;
#ifdef TARGET_PC
/* PC: the word at D_8008F99C + 0xC4 is the variable D_8008FA60 (the main program's D_8008F99C ends there). */
extern s32 D_8008FA60;
#else
extern S8008F99C D_8008F99C;
#endif
extern S800A5FB8 D_800A5FB8;

s32 func_8010F170_ovl3(void) {
#ifdef TARGET_PC /* PC: D_8008FA60, as above */
    s32 n = D_800A5FB8.unk70[D_8008FA60];
#else
    s32 n = D_800A5FB8.unk70[D_8008F99C.unkC4];
#endif

    return n - (n != 0);
}
