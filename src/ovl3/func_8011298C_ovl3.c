#include "common.h"

u8 *func_80008184(u8 *, s32);
s8 *func_80112920_ovl3(u8 *, u8 *, u8 *);
extern u8 D_801488B8[];

u8 *func_8011298C_ovl3(u8 *s, u8 *arg1) {
    u8 *p;

    if (*s == 0) {
        return D_801488B8;
    }
    p = func_80008184(s, (s32)arg1);
    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112920_ovl3(p, s, arg1);
    }
    return p;
}
