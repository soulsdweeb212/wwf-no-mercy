#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
extern s32 D_80104BF0;
extern s32 D_80104C00;
extern u16 D_8010663E;

s32 func_800E88AC_ovl1(s32 arg0, s32 arg1) {
    s32 r = 0;

    if (D_8010663E & 0xC00) {
        D_80104C00 = 0x406;
        D_80104BF0 ^= 1;
    } else if (D_8010663E & 0x8000) {
        if (D_80104BF0 == 0) {
            D_80104C00 = 0x405;
            r = 1;
        } else {
            D_80104C00 = 0x403;
            r = -1;
        }
    } else if (D_8010663E & 0x4000) {
        if (D_80104BF0 == 0) {
            D_80104BF0 = 1;
            D_80104C00 = 0x406;
        } else {
            r = -1;
            D_80104C00 = 0x403;
        }
    }
    if (arg0 == 0xF5F3) {
        func_800DD5A4_ovl1(0xF5F3, 0x9B, arg1 * 20, 0x30, 0);
        func_800DD5A4_ovl1(0xF15B, 0x9B, arg1 * 20 + D_80104BF0 * 14, 0x30, 0x101);
    } else {
        func_800DD5A4_ovl1(arg0, 0xE0, arg1 * 20, 0x30, 0);
        func_800DD5A4_ovl1(0xF15B, 0xE0, arg1 * 20 + D_80104BF0 * 14, 0x30, 0x101);
    }
    return r;
}
