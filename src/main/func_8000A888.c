#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A690, func_8000B530 and D_80047E90 */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
#endif
extern u8 D_800980DC[];
extern u8 D_800980D1[];

s32 func_8000A9A8(u32 a);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A900 */
u8 *func_8000A900(void);
#endif

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 reach func_8000B530 and func_8000A690 unchanged,
 * as their two arguments (no instruction before either jal writes a0 or a1). The PC takes them and passes them on.
 * D_800980D1 is the address of D_80097FE0 + 0xF1, inside the same records of 0x114 bytes; the PC names it so, because
 * a variable of its own would be other memory. */
extern u8 D_80097FE0[];

u8 *func_8000A888(s32 a, s32 b) {
    if (D_80047E90 != NULL) {
        return func_8000B530(a, b) + 0x15;
    }
    return D_80097FE0 + 0xF1 + func_8000A690(a, b) * 0x114;
}
#else
u8 *func_8000A888(void) {
    u8 *p;
    if (D_80047E90 != 0) {
        p = func_8000B530() + 0x15;
    } else {
        p = D_800980D1 + func_8000A690() * 0x114;
    }
    return p;
}
#endif
