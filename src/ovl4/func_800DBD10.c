#include "common.h"

s32 func_8000A5C4();
s32 func_800DB698();
s32 func_800DB9A8();
#ifndef TARGET_PC /* on PC, it is the list of port_decls.h's D_801520B0 */
extern s32 D_801520C0;
#endif

void func_800DBD10(void) {
#ifdef TARGET_PC
    D_801520B0.dl = NULL;
#else
    D_801520C0 = 0;
#endif
    func_800DB698();
    func_800DB9A8();
    func_8000A5C4();
}
