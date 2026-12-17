#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E3934_ovl1 and func_800ECDCC_ovl1 */
u16 *func_800E3934_ovl1(void);
u32 func_800ECDCC_ovl1(u16);
#endif

s32 func_800ECE78_ovl1(void) {
#ifdef TARGET_PC
    /* PC: func_800E3934_ovl1 returns void * (port_decls.h); the record it points to starts with this 16-bit value. */
    u16 *record = func_800E3934_ovl1();
    u16 v = *record;
#else
    u16 v = *func_800E3934_ovl1();
#endif
    s32 r;

    if (v == 0) {
        return -1;
    }
    r = (func_800ECDCC_ovl1(v) >> 4) & 0xF;
    if (r >= 7) {
        return -1;
    }
    return r;
}
