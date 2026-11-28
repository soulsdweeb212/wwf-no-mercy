#include "common.h"

extern s16 func_80003E90(s16);
extern s16 D_80062FE4;
extern u16 D_80062FE8;
s16 func_80003F84(void) {
    s16 r;
    s16 a;
    if ((D_80062FE8 & 0x7F) == 0) {
        a = func_80003E90(D_80062FE8);
        if (a == func_80003E90(D_80062FE4)) {
            r = -1;
            goto done;
        }
    }
    r = D_80062FE8;
    D_80062FE8 = r + 1;
    if ((s16)D_80062FE8 >= 0x3FE) {
        D_80062FE8 = 0;
    }
done:
    return r;
}
