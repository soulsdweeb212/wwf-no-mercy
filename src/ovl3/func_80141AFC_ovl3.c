#include "common.h"

extern u8 D_8014E3DC[];

s32 func_80141AFC_ovl3(s32 arg0) {
    s32 i;

    for (i = 0; i < 0x30; i++) {
        if (D_8014E3DC[i] == arg0) {
            return i;
        }
    }
    return 0;
}
