#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A690, func_8000B530 and D_80047E90 */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
#endif
extern u8 D_800980BC[];
extern s32 func_80007E40(u8);
extern u8 D_80045880[], D_800458C0[], D_80064260[], D_80065060[], D_80065E60[];

u8 *func_8000A830(void) {
    u8 *p;
    if (D_80047E90 != 0) {
        p = func_8000B530();
    } else {
        p = D_800980BC + func_8000A690() * 0x114;
    }
    return p;
}



