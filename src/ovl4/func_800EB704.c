#include "common.h"

s32 func_800EB5E0();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB760 */
s32 func_800EB760(s32);
#endif

void func_800EB704(s32 arg0) {
    func_800EB5E0();
    func_800EB760(arg0);
}
