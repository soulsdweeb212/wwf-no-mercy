#include "common.h"

s32 func_80002268(s32 *);
s32 func_8011BC40_ovl2();
extern s32 D_801055C0;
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
