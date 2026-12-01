#include "common.h"

u8 *func_80008184(s32, s32);
extern u8 D_801488B8[];

u8 *func_801134C8_ovl3(u8 *arg0) {
    u8 *p;

    if (arg0 == NULL || (p = func_80008184((arg0[0] << 8) | arg0[1], 0xB)) == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        p[0] = arg0[0];
        p[1] = arg0[1];
        p[2] = 0;
    }
    return p;
}
