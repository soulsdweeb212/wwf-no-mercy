/* func_80001A78: sets a tint colour of the display list being built. Suggested name: setTint(slot, rgba).
 *
 *     func_80001918(D_80043611, slot & 0xFF, rgba);
 *
 * D_80043611 is the low byte of the s16 D_80043610, the display-list buffer index (0 or 1), so the range check of
 * func_80001918's first parameter always passes. Callers: func_8000E6D0, which sets slot 0 to its four arguments and
 * turns the tint mode on (D_80047EB2 = 1), and func_8000E70C, which sets all four slots back to {0x80, 0x80, 0x80,
 * 0xFF} and turns it off. The C declares rgba as s32; it is the address of four bytes, R G B A. */
#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001918 */
s32 func_80001918(u8, s32, s32);
#endif
extern u8 D_80043611;

#ifdef TARGET_PC
/* PC: arg1 is the address of four bytes, an s32 on the N64. */
void func_80001A78(s32 arg0, u8 *arg1) {
#else
void func_80001A78(s32 arg0, s32 arg1) {
#endif
    func_80001918(D_80043611, arg0 & 0xFF, arg1);
}
