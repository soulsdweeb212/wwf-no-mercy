#include "common.h"

u8 *func_80008184(u8 *, s32);
void func_8010CB60_ovl2(u8 *, u8 *);
extern u8 D_8012581C[];

/* func_8010CBA0_ovl2 - name: cachedName(name)
 *
 * Returns the copy of a name that the main program's text cache keeps (func_80008184 with the name's address as the
 * key and 6 as its kind): when the entry is new (its first byte 0xFF), fills it with func_8010CB60_ovl2 (the text
 * D_80125864 followed by the name). An empty name, or a full cache, gives the empty text D_8012581C.
 *
 * Worth knowing:
 *   - The cache has 40 entries of 0x58 bytes (D_8009EDD8, made by func_8000A4DC); func_80008110 finds an entry by
 *     its two numbers at +0x50 and +0x54. Only the cache's own functions read or write those two numbers
 *     (func_80008110, func_80008184, func_80008214, func_8000A4DC).
 *   - Overlay 3's func_80112A4C_ovl3 also asks the cache with the kind 6.
 */
u8 *func_8010CBA0_ovl2(u8 *s) {
    u8 *p;

    if (*s == 0) {
        return D_8012581C;
    }
    p = func_80008184(s, 6);
    if (p == NULL) {
        return D_8012581C;
    }
    if (*p == 0xFF) {
        func_8010CB60_ovl2(p, s);
    }
    return p;
}
