#include "common.h"

#ifdef TARGET_PC
/* PC: the types of func_800DD7E8_ovl1's PC definition (the N64 C declares it without parameters). */
u8 *func_800DD7E8_ovl1(u8 *arg0, s32 arg1);
#else
u8 *func_800DD7E8_ovl1();
#endif
u8 *func_80112920_ovl3(u8 *, u8 *, u8 *);

/* func_801171AC_ovl3 - name: writeTitledNames(dst, ids, name, name2)
 *
 * Writes at dst: the character text ids[0] and a second one (below) when ids[0] is not 0, then name with name2
 * (func_80112920_ovl3), then the character text ids[1] when it is not 0; ends it with 0.
 *
 * Worth knowing:
 *   - The second text is meant to be the full-width space "\x81\x40", but the code passes its address as a character
 *     code: 0x80154B38, negative as an s32, for which func_800DD740_ovl1 finds no character and gives D_800F3684.
 */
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
