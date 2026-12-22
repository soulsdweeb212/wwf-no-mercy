#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
extern u16 D_8010663E;

s32 func_801104A0_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 r;
    s32 y = arg2 <= 0 ? 0x1B8 : 0x168;

    if (arg0 >= 0) {
        func_800DD5A4_ovl1(arg0, y, 0xD0, 0x30, 0x100);
    }
    r = 0;
    if (D_8010663E & 0x2000) {
        r = -1;
    } else if (D_8010663E & 2) {
        r = 1;
    }
    return r;
}
