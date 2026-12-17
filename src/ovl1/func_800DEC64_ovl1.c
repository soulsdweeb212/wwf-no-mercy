#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011E028_ovl2 (it reads one parameter) */
s32 func_8011E028_ovl2();
#endif
extern s16 D_8010648C;

/* func_800DEC64_ovl1 - name: sceneUpdate(frame)
 *
 * While D_8010648C is set, passes frame on to overlay 2's func_8011E028_ovl2.
 *
 * Worth knowing:
 *   - In C it takes no parameter: its caller's a0 reaches func_8011E028_ovl2 unchanged.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameter: its caller's a0 reaches func_8011E028_ovl2 unchanged (no instruction
 * before the jal writes a0), and that function reads it. The PC takes it and passes it on. */
void func_800DEC64_ovl1(s32 arg0) {
    if (D_8010648C != 0) {
        func_8011E028_ovl2(arg0);
    }
}
#else
void func_800DEC64_ovl1(void) {
    if (D_8010648C != 0) {
        func_8011E028_ovl2();
    }
}
#endif
