#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011E404_ovl2 (it reads one parameter) */
s32 func_8011E404_ovl2();
#endif
extern s16 D_8010648C;

/* func_800DEC8C_ovl1 - name: sceneSort(depth)
 *
 * While D_8010648C is set, passes depth on to overlay 2's func_8011E404_ovl2, which puts its quads in front of or
 * behind the wrestlers by it (inferred).
 *
 * Worth knowing:
 *   - In C it takes no parameter: its caller func_800DA568_ovl1 puts func_800DA3F4_ovl1's result in a0 (in the jal's
 *     delay slot), and a0 reaches func_8011E404_ovl2 unchanged.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameter: its caller's a0 reaches func_8011E404_ovl2 unchanged (no instruction
 * before the jal writes a0), and that function reads it. The PC takes it and passes it on. */
void func_800DEC8C_ovl1(s32 arg0) {
    if (D_8010648C != 0) {
        func_8011E404_ovl2(arg0);
    }
}
#else
void func_800DEC8C_ovl1(void) {
    if (D_8010648C != 0) {
        func_8011E404_ovl2();
    }
}
#endif
