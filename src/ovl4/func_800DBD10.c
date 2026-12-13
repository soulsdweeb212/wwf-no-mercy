#include "common.h"

s32 func_8000A5C4();
s32 func_800DB698();
s32 func_800DB9A8();
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801520C0 */
extern s32 D_801520C0;
#endif

void func_800DBD10(void) {
    D_801520C0 = 0;
    func_800DB698();
    func_800DB9A8();
    func_8000A5C4();
}
