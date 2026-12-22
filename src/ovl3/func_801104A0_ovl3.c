#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
#ifdef TARGET_PC
/* PC: D_8010663E is no variable of its own: +0x06 of overlay 1's PadRecord D_80106638. */
#define D_8010663E (D_80106638.pressed)
#else
extern u16 D_8010663E;
#endif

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
