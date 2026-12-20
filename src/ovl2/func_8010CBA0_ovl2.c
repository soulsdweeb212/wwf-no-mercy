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
    /* PC: func_80008184 keeps up to 40 entries under a pair of s32 numbers (+0x50 and +0x54 of an entry); this file
     * passes the text's address as the first. That number is never used as an address: func_80008110 compares it,
     * func_80008184 tests it for 0, and func_80008214 and func_8000A4DC clear it. So the PC passes the address's low
     * 32 bits. Two texts never share them while both are cached: every text here is a name that func_8000A830 finds,
     * inside the heap block D_80047E90 (0x6660 bytes) or D_80047E98, D_80069670 (the name for none) or, while
     * D_80047E90 is 0, the records of D_80097FE0. Places in one object differ in their low 32 bits; places in two of
     * them would have to lie a multiple of 4 GB apart, which the program's data and its small heap blocks do not
     * (inferred: true of both PC systems, not promised by C). Low 32 bits of 0 would read as no key (func_80008184
     * returns NULL and the empty text shows); no name lies at such an address there (inferred, as above). */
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
