#include "common.h"

s16 func_80114568_ovl5(s32 arg0) {
    if (arg0 == 0x24) {
        arg0 = 0;
    }
    if (arg0 == 0x25) {
        arg0 = 0xF;
    }
    if (arg0 == 0x26) {
        arg0 = 0x23;
    }
    if (arg0 == 0x27) {
        arg0 = 8;
    }
    if ((u32)arg0 >= 0x24) {
        return 0;
    }
    return arg0 * 0xFF / 35;
}
