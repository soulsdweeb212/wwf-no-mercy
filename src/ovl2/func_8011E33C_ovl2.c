#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_801056D4[4]: this file uses entries 0 to 2 */
extern s16 D_801056D4[3];
#endif

/* func_8011E33C_ovl2 - name: addToLight(red, green, blue)
 *
 * Adds the three values to the scene's light colour D_801056D4, each kept within 0 and 0xFF.
 */
void func_8011E33C_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    s32 v[3];
    s32 i;

    v[0] = arg0;
    v[1] = arg1;
    v[2] = arg2;
    for (i = 0; i < 3; i++) {
        D_801056D4[i] += v[i];
        if (D_801056D4[i] < 0) {
            D_801056D4[i] = 0;
        }
        if (D_801056D4[i] >= 0x100) {
            D_801056D4[i] = 0xFF;
        }
    }
}
