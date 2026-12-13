#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 and func_800EB6D4 */
s32 func_80142E24(u8 *a);
void func_800EB6D4(void *, s32);
#endif

#ifdef TARGET_PC /* on PC, a void *: the callers pass pointers to record types of their own */
s32 func_80142E24(void *a) {
    u8 f = ((u8 *)a)[0xEF];
#else
s32 func_80142E24(u8 *a) {
    u8 f = a[0xEF];
#endif
    s32 r;

    if (f & 1) {
        r &= -((f & 2) == 0);
        if (f & 4) r = 1;
        if (f & 8) r = 2;
        r &= -((f & 0x10) == 0);
        if (f & 0x20) r = 3;
    } else {
        r = -1;
    }
    return r;
}

