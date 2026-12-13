#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011D30 */
extern u8 *func_80011D30(s16);
#endif

u8 func_80130898(s16 arg0, s32 arg1) {
    u8 *p = func_80011D30(arg0);
    s32 i = 0;
    do {
        u8 c = p[0];
        i++;
        if (c != 0 && p[1] == arg1) return c;
        p += 2;
    } while (i < 8);
    return 0;
}
