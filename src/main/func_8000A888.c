#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A690, func_8000B530 and D_80047E90 */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
#endif
extern u8 D_800980DC[];
extern u8 D_800980D1[];

s32 func_8000A9A8(u32 a);

u8 *func_8000A900(void);

u8 *func_8000A888(void) {
    u8 *p;
    if (D_80047E90 != 0) {
        p = func_8000B530() + 0x15;
    } else {
        p = D_800980D1 + func_8000A690() * 0x114;
    }
    return p;
}
