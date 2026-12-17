#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003E90 */
extern s16 func_80003E90(s16);
#endif
extern s16 D_80062FE4;
extern u16 D_80062FE8;
s16 func_80003F84(void) {
    s16 r;
    if ((D_80062FE8 & 0x7F) == 0 && func_80003E90(D_80062FE8) == func_80003E90(D_80062FE4)) {
        r = -1;
    } else {
        r = D_80062FE8;
        D_80062FE8 = r + 1;
        if ((s16)D_80062FE8 >= 0x3FE) {
            D_80062FE8 = 0;
        }
    }
    return r;
}
