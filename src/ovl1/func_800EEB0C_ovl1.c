#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
} Unk54;

extern u8 D_80097ED2;
extern Unk54 *D_80097F14;

s32 func_800EEB0C_ovl1(void) {
    switch (D_80097F14->unk10 & 0xF0) {
        case 0x10:
            if (D_80097ED2 == 0) {
                return -1;
            }
            break;
        case 0x20:
            if (D_80097ED2 == 1) {
                return -1;
            }
            break;
        case 0x30:
            if (D_80097ED2 == 2) {
                return -1;
            }
            break;
        case 0x40:
            if (D_80097ED2 == 3) {
                return -1;
            }
            break;
    }
    return 0;
}
