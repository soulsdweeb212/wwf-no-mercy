#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008630 */
extern s32 func_80008630(u8);
#endif
extern s32 D_8004597C;
extern s32 D_800A4038[];
extern u16 D_800BD900[];

s32 func_80008720(u8 *s) {
    s32 i;
    s32 a, b;

    switch (s[0]) {
    case 0x50:
    case 0x70:
        if (s[2] == 0x30) {
            i = D_8004597C;
        } else {
            i = (s[2] - 0x31) & 3;
        }
        return D_800A4038[i];
    case 0x63:
    case 0x43:
        if (s[2] == 0x30) {
            i = 0;
        } else {
            i = (s[2] - 0x31) & 7;
        }
        return D_800BD900[i] & 0xFFF;
    default:
        a = func_80008630(s[0]);
        b = func_80008630(s[1]);
        return (a << 8) + (b << 4) + func_80008630(s[2]);
    }
}
