#include "common.h"

#ifdef TARGET_PC
/* PC: the types of func_800DD7E8_ovl1's PC definition (the N64 C declares it without parameters). */
u8 *func_800DD7E8_ovl1(u8 *arg0, s32 arg1);
#else
u8 *func_800DD7E8_ovl1();
#endif
u8 *func_80112920_ovl3(u8 *, u8 *, u8 *);

void func_801171AC_ovl3(u8 *p, u16 *ids, u8 *name, u8 *name2) {
    if (ids[0] != 0) {
        p = func_800DD7E8_ovl1(p, ids[0]);
#ifdef TARGET_PC
        /* PC: the N64 passes the address of the text "\x81\x40" (D_80154B38) where func_800DD7E8_ovl1 takes a
         * character code. That number, 0x80154B38, is negative as an s32, so func_800DD740_ovl1 finds no character
         * for it and the copy is its text for none, D_800F3684. The PC passes the same number, never an address. */
        s32 codeAsOnN64 = (s32)0x80154B38;
        p = func_800DD7E8_ovl1(p, codeAsOnN64);
#else
        p = func_800DD7E8_ovl1(p, "\x81\x40");
#endif
    }
    p = func_80112920_ovl3(p, name, name2);
    if (ids[1] != 0) {
        p = func_800DD7E8_ovl1(p, ids[1]);
    }
    *p = 0;
}
