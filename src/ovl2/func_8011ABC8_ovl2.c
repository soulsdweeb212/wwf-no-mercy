#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D2F8_ovl2 (it reads an s32 where this file passes an s16) */
s32 func_8011D2F8_ovl2(s16, s32, s32);
#endif
extern s16 D_8015C8E0;

/* func_8011ABC8_ovl2 - name: showSceneModels(arg0)
 *
 * Calls func_8011D2F8_ovl2 with the current set D_8015C8E0, no second choice, and arg0.
 */
void func_8011ABC8_ovl2(s32 arg0) {
    func_8011D2F8_ovl2(D_8015C8E0, 0, arg0);
}
