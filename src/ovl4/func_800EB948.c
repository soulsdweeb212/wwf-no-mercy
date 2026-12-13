#include "common.h"

extern u16 D_80159A18[];
extern s16 D_80159A30[];
s32 func_8012E0DC();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_8012E294 */
s32 func_8012E13C();
s32 func_8012E294();
#endif

void func_800EB948(u8 *arg0, s32 arg1) {
    if (arg1 == -1) {
        *(s32 *)(arg0 + 0x18) = *(s32 *)(arg0 + 0x18) + 1;
    } else {
        *(s32 *)(arg0 + 0x18) = arg1;
    }
    *(u16 *)(arg0 + 0x88) |= 1;
}


