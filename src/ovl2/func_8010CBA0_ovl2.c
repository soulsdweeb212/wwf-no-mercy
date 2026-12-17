#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008184 (it takes two s32s) */
u8 *func_80008184(u8 *, s32);
#endif
void func_8010CB60_ovl2(u8 *, u8 *);
extern u8 D_8012581C[];

u8 *func_8010CBA0_ovl2(u8 *s) {
    u8 *p;

    if (*s == 0) {
        return D_8012581C;
    }
#ifdef TARGET_PC
    /* PC: func_80008184 keeps its entries under a pair of numbers, s32s that func_80008110 compares and keeps at +0x50
     * of an entry; this file passes the text's address as the first number. The PC passes the address's low 32 bits:
     * the number only tells the entries apart (inferred: func_80008110 compares it and nothing else reads it). */
    s32 textKey = (s32)(uptr)s;
    p = func_80008184(textKey, 6);
#else
    p = func_80008184(s, 6);
#endif
    if (p == NULL) {
        return D_8012581C;
    }
    if (*p == 0xFF) {
        func_8010CB60_ovl2(p, s);
    }
    return p;
}
