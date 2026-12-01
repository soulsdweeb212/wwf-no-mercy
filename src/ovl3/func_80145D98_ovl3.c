#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

extern Game D_800A9478;
s32 func_8010A070_ovl3(s32, s32);

s32 func_80145D98_ovl3(void) {
    s32 i;
    s32 j;

    for (i = 0; i < D_800A9478.unk112 - 1; i++) {
        for (j = i; j < D_800A9478.unk112; j++) {
            if (func_8010A070_ovl3(i, j) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
