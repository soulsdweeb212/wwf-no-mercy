#include "common.h"

typedef struct { u8 pad0[0xC4]; s32 unkC4; } S8008F99C;
typedef struct { u8 pad0[0x70]; s32 unk70[4]; } S800A5FB8;
extern S8008F99C D_8008F99C;
extern S800A5FB8 D_800A5FB8;

s32 func_8010F170_ovl3(void) {
    s32 n = D_800A5FB8.unk70[D_8008F99C.unkC4];

    return n - (n != 0);
}
