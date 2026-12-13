#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A690, func_8000B530 and D_80047E90 */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
#endif
extern u8 D_800980BC[];
extern s32 func_80007E40(u8);
extern u8 D_80045880[], D_800458C0[], D_80064260[], D_80065060[], D_80065E60[];

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 reach func_8000B530 and func_8000A690 unchanged,
 * as their two arguments (no instruction before either jal writes a0 or a1). The PC takes them and passes them on.
 * D_800980BC is the address of D_80097FE0 + 0xDC, inside the same records of 0x114 bytes; the PC names it so, because
 * a variable of its own would be other memory. */
extern u8 D_80097FE0[];

u8 *func_8000A830(s32 a, s32 b) {
    if (D_80047E90 != NULL) {
        return func_8000B530(a, b);
    }
    return D_80097FE0 + 0xDC + func_8000A690(a, b) * 0x114;
}
#else
u8 *func_8000A830(void) {
    u8 *p;
    if (D_80047E90 != 0) {
        p = func_8000B530();
    } else {
        p = D_800980BC + func_8000A690() * 0x114;
    }
    return p;
}
#endif



