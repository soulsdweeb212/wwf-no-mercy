#include "common.h"

#ifdef TARGET_PC
/* PC: the type of func_80002268's definition (a scene's root node). */
void func_80002268(void *);
#else
s32 func_80002268(s32 *);
#endif
s32 func_8011BC40_ovl2();
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801055C0 */
extern s32 D_801055C0;
#endif
extern s16 D_8010648C;

/* func_800DEA70_ovl1 - name: sceneSubmit()
 *
 * Draws the scene's tree (func_80002268), and while D_8010648C is set calls overlay 2's func_8011BC40_ovl2.
 */
void func_800DEA70_ovl1(void) {
    func_80002268(&D_801055C0);
    if (D_8010648C != 0) {
        func_8011BC40_ovl2();
    }
}
