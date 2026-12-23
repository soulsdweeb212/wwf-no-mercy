#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 (group A's section): an Ovl5Resource * */
u8 *func_801084CC_ovl5(s16 id);
#endif

u8 func_80130C6C_ovl5(s16 file, s32 i, s32 *arg2, u8 *arg3, u8 *name, u8 *text, u8 *arg6, s16 *arg7, s16 *arg8) {
#ifdef TARGET_PC
    /* PC: the resource's bytes follow its 8-byte header (Ovl5Resource's data). */
    u8 *p = func_801084CC_ovl5(file)->data;
#else
    u8 *p = func_801084CC_ovl5(file) + 8;
#endif
    u8 n = *p++;
    s32 b0, b1, b2, b3;
    s32 hi, lo;

    if (i >= 0 && i < n) {
        while (--i != -1) {
            p += 10;
            while (*p++ != 0) {
            }
            while (*p++ != 0) {
            }
        }
        b0 = *p++;
        b1 = *p++;
        b2 = *p++;
        b3 = *p++;
        b0 <<= 24;
        b1 <<= 16;
        b2 <<= 8;
        *arg2 = b0 | b1 | b2 | b3;
        *arg3 = *p++;
        *arg6 = *p++;
        hi = *p++;
        lo = *p++;
        *arg7 = (hi << 8) | lo;
        hi = *p++;
        lo = *p++;
        *arg8 = (hi << 8) | lo;
        while ((*name++ = *p++) != 0) {
        }
        while ((*text++ = *p++) != 0) {
        }
    }
    return n;
}
