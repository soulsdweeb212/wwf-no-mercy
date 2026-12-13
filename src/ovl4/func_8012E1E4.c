#include "common.h"

s32 func_8012E1CC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C();
#endif

void func_8012E1E4(void) {
    func_8012E1CC(func_8012EA9C());
}
