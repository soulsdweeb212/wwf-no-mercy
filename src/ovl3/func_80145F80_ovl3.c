#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

extern Game D_800A9478;

/* counts the bits of the players */
s32 func_80145F80_ovl3(s32 arg0) {
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < D_800A9478.unk112; i++) {
        n += (arg0 >> i) & 1;
    }
    return n;
}
