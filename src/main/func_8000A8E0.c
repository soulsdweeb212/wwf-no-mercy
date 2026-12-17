#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B530 */
s32 func_8000B530();
#endif

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 reach func_8000B530 unchanged (no instruction
 * before the jal writes them). The PC takes them and passes them on. The result is an address, 0x20 bytes into the
 * record, an s32 on the N64. */
u8 *func_8000A8E0(s32 a, s32 b) {
    u8 *record = func_8000B530(a, b);

    return record + 0x20;
}
#else
s32 func_8000A8E0(void) {
    return func_8000B530() + 0x20;
}
#endif
