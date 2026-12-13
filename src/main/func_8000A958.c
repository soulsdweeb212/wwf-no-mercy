#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares these */
extern s32 func_8000AE78();
extern u8 *func_8000B4B8();
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
#endif
extern u8 D_800980DC[];
extern u8 D_800980D1[];

s32 func_8000A958(s32 a, s32 b) {
#ifdef TARGET_PC
    /* PC: the N64 code passes nothing to func_8000AE78 in C, but a0 still holds a there. The byte is read unsigned
     * (lbu). */
    s32 v = (u8)func_8000B4B8(func_8000AE78(a), b)[0x4A];
#else
    s32 v = func_8000B4B8(func_8000AE78(), b)[0x4A];
#endif
    if (v < 0) {
        v = 0;
    } else if (v >= 0x28) {
        v = 0x23;
    }
    return v;
}



