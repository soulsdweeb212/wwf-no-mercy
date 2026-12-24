#include "common.h"

extern s32 D_8014E1F4[];

/* func_801293F4_ovl3 - name: gradeText(value)
 *
 * One of six texts of D_8014E1F4 for a value (inferred: a move's grade): 5 for 0, else the first i of 0 to 3 with
 * value >= 0x24 - 10 * i, or 4.
 */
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
