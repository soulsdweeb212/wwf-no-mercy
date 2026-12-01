#include "common.h"

u8 *func_800DD7E8_ovl1();
u8 *func_80112920_ovl3(u8 *, u8 *, u8 *);

void func_801171AC_ovl3(u8 *p, u16 *ids, u8 *name, u8 *name2) {
    if (ids[0] != 0) {
        p = func_800DD7E8_ovl1(p, ids[0]);
        p = func_800DD7E8_ovl1(p, "\x81\x40");
    }
    p = func_80112920_ovl3(p, name, name2);
    if (ids[1] != 0) {
        p = func_800DD7E8_ovl1(p, ids[1]);
    }
    *p = 0;
}
