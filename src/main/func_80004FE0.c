#include "common.h"

extern u8 D_80043650[];
extern u8 D_8006330C[];
extern u16 D_8006331C;
s32 func_80004FE0(void) {
    s32 i;
    for (i = 0; i < 11; i++) {
        if (D_8006330C[i] != D_80043650[i]) break;
    }
    if (i == 11) {
        if (D_8006331C == 0x3738) return 1;
    }
    return 0;
}
