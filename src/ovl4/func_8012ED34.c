#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800055D8 */
f32 func_800055D8();
#endif
s32 func_8012E178(f32);

void func_8012ED34(void) {
    func_8012E178(func_800055D8());
}