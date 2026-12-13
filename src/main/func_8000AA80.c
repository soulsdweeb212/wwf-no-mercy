#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the functions and D_80047E90; the rest is not used on PC */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern void func_8001AC44(s32, void *);
extern s32 D_80047E90;
#endif
extern u8 D_80097FE0[];
#ifndef TARGET_PC /* the PC reads D_80097FE2 as D_80097FE0 + 2 (see below) and does not use the rest */
extern u8 D_80097FE2[];
extern u8 func_800F4BAC[];

s8 func_8000AB9C(void);

s32 func_8000AB64(void);

s32 func_8000AAF4(void);
#endif

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 reach func_8000B530 and func_8000A690 unchanged,
 * as their two arguments (no instruction before either jal writes a0 or a1). The PC takes them and passes them on.
 * func_8000B530 returns nothing on the N64 and leaves the record's address in v0; its PC version returns it.
 * D_80097FE2 is the address of D_80097FE0 + 2, inside the same records of 0x114 bytes (BSS of the main program); the
 * PC names it so, because a variable of its own would be other memory. */
s32 func_8000AA80(s32 a, s32 b) {
    s32 v;
    if (D_80047E90 != NULL) {
        v = *(u16 *)(func_8000B530(a, b) + 0x48);
        if (v < 0) {
            v = 0;
        } else if (v >= 0x1F8) {
            v = 0x1F3;
        }
        return v;
    }
    return *(u16 *)(D_80097FE0 + 2 + func_8000A690(a, b) * 0x114);
}
#else
s32 func_8000AA80(void) {
    s32 v;
    if (D_80047E90 != 0) {
        v = *(u16 *)(func_8000B530() + 0x48);
        if (v < 0) {
            v = 0;
        } else if (v >= 0x1F8) {
            v = 0x1F3;
        }
        return v;
    }
    return *(u16 *)(D_80097FE2 + func_8000A690() * 0x114);
}
#endif
