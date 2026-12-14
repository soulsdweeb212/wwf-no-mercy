#include "common.h"

#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A18 ((u16 *)(D_80159990 + 0x88))
#define D_80159A30 ((s16 *)(D_80159990 + 0xA0))
#else
extern u16 D_80159A18[];
extern s16 D_80159A30[];
#endif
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


