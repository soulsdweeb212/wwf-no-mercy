#include "common.h"

typedef struct {
    u8 pad0[0x120];
    s32 unk120;
    s32 unk124;
} Node;

extern Node *D_80155628;

s32 func_80108630_ovl3(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x60; i++) {
        if (D_80155628[i].unk120 == 0) {
            n++;
        }
    }
    return n;
}
