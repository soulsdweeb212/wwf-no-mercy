#include "common.h"

u8 func_80130C6C_ovl5(s16 file, s32 i, s32 *arg2, u8 *arg3, u8 *name, u8 *text, u8 *arg6, s16 *arg7, s16 *arg8);
u8 *func_80130DF0_ovl5(s32 n, u8 *buf);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
s32 func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 and func_801409D4_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9A5C_ovl1 */
u8 func_800D9A5C_ovl1(u8);
#endif
extern s16 D_801507B0;
extern u8 D_801507B2;

/* Draws one row of the item list. */
s32 func_801309B4_ovl5(s32 arg0, s32 i) {
    u8 name[0x40];
    u8 text[0x40];
    u8 buf[0x20];
    s32 price = 0;
    u8 kind = 0;
    u8 unk;
    s16 a;
    s16 b;

    func_80130C6C_ovl5(D_801507B0, i, &price, &kind, name, text, &unk, &a, &b);
    func_801390A8_ovl5(2, arg0, -0x19, 0, 0x64, 0xE, 0x4A12, 0x4A11, -1, -1, 0);
    func_8013AB54_ovl5(2, arg0 + 6, -0x19, 0, 0xC, 0xA, name, 0x25, arg0, -1);
    func_801409D4_ovl5(2, arg0, 0, 0x80, 0, 0);
    if (func_800D9A5C_ovl1(kind)) {
        if (kind < 0xC) {
            func_801390A8_ovl5(2, arg0 + 0xC, 0x37, 0, 0x28, 0xE, 0x4AA0, 0x4A9F, arg0, -1, 0);
        } else {
            func_801390A8_ovl5(2, arg0 + 0xC, 0x37, 0, 0x28, 0xE, 0x4AA4, 0x4AA3, arg0, -1, 0);
        }
        return 0;
    }
    price = (s32)(price * (f32)(100 - D_801507B2) * 0.01f) / 10 * 10;
    if (price < 10) {
        price = 10;
    }
    func_8013B0D8_ovl5(2, arg0 + 0xC, 0x37, 0, 8, 10, func_80130DF0_ovl5(price, buf), 5, 0, 0, 0x28, 0xE, 0x4A10, 0x4A0F, arg0, -1);
    func_801409D4_ovl5(2, arg0 + 6, 0, 0x80, 0, 0);
    return 0;
}
