#include "common.h"

typedef struct {
    u8 pad0[6];
    u16 unk6;
} Pad;

extern u16 D_8014FE44[];

s32 func_80134280_ovl3(Pad *arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (arg0->unk6 & D_8014FE44[i]) {
            return i;
        }
    }
    return -1;
}
