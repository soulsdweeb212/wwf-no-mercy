#include "common.h"

typedef struct Item {
    s32 unk0;
    char pad4[0xB4 - 0x4];
} Item;
extern Item D_8016AE10[];
extern s32 D_80159628;
extern u8 D_8016B928;

s32 func_801409B8(void) {
    s32 slot = -1;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (D_8016AE10[i].unk0 != -1) {
            continue;
        }
        if (D_80159628 < 0xA) {
            if (i == 4 && (D_8016B928 & 1)) {
                continue;
            }
            if (i == 5 && (D_8016B928 & 2)) {
                continue;
            }
        } else if (D_80159628 == 0x18) {
            if (i == 4 && (D_8016B928 & 0x20)) {
                continue;
            }
            if (i == 5 && (D_8016B928 & 0x40)) {
                continue;
            }
        }
        if (slot == -1) {
            slot = i;
        }
    }
    return slot;
}
