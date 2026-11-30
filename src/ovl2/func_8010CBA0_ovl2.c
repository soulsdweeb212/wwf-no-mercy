#include "common.h"

u8 *func_80008184(u8 *, s32);
void func_8010CB60_ovl2(u8 *, u8 *);
extern u8 D_8012581C[];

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
