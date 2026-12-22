#include "common.h"

#ifdef TARGET_PC
/* PC: D_8014E1F4 holds the addresses of six texts of overlay 3's data (D_8014E1DC to D_8014E1F0), which this function
 * returns, so they are u8 pointers (s32s on the N64). */
extern u8 *D_8014E1F4[6];

/* PC: the result is a text's address, a u8 pointer (an s32 on the N64). */
u8 *func_801293F4_ovl3(s32 value) {
    s32 i;

    i = 0;
    if (value == 0) {
        i = 5;
    } else {
        for (i = 0; i < 4; i++) {
            if (value >= 0x24 - i * 10) {
                break;
            }
        }
    }
    return D_8014E1F4[i];
}
#else
extern s32 D_8014E1F4[];

s32 func_801293F4_ovl3(s32 arg0) {
    s32 i;

    i = 0;
    if (arg0 == 0) {
        i = 5;
    } else {
        for (i = 0; i < 4; i++) {
            if (arg0 >= 0x24 - i * 10) {
                break;
            }
        }
    }
    return D_8014E1F4[i];
}
#endif
