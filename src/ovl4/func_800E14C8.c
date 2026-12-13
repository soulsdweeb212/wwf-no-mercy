#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DCC74 */
s32 func_800DCC74(s32 *);
#endif
extern s32 D_801448E4;

void func_800E14C8(void) {
    func_800DCC74(&D_801448E4);
}
