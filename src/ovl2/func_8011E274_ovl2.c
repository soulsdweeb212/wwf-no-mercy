#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_801056D4[4]: this file uses entries 0 to 2 */
extern s16 D_801056D4[3];
#endif

/* func_8011E274_ovl2 - name: moveLightTowards(colour, step)
 *
 * For red, green and blue (the three ints at colour): a value of 0 or more sets the scene's light D_801056D4 to it;
 * a negative value (~target) moves the light by step towards target.
 */
void func_8011E274_ovl2(s32 *arg0, s32 arg1) {
    s32 i;
    s32 v;

    for (i = 0; i < 3; i++) {
        if (arg0[i] < 0) {
            v = ~arg0[i];
            if (D_801056D4[i] != v) {
                if (D_801056D4[i] < v) {
                    D_801056D4[i] += arg1;
                    if (v < D_801056D4[i]) {
                        D_801056D4[i] = v;
                    }
                } else {
                    D_801056D4[i] -= arg1;
                    if (D_801056D4[i] < v) {
                        D_801056D4[i] = v;
                    }
                }
            }
        } else {
            D_801056D4[i] = arg0[i];
        }
    }
}
