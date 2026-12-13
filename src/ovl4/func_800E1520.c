#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DCC74 */
s32 func_800DCC74(s32 *);
#endif
extern s32 D_80144AC0;

void func_800E1520(void) {
    func_800DCC74(&D_80144AC0);
}
