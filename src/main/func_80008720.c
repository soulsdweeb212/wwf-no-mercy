/* func_80008720: turns the three characters of a name code (the "xyz" of "%xyz" in a text) into a wrestler id.
 * Suggested name: nameCodeId(code).
 *
 *     'P' or 'p', any character, digit d:  D_800A4038[d == '0' ? D_8004597C : (d - '1') & 3]     a man's id
 *     'C' or 'c', any character, digit d:  D_800BD900[d == '0' ? 0 : (d - '1') & 7] & 0xFFF
 *     anything else: three hexadecimal digits (func_80008630), code[0] * 256 + code[1] * 16 + code[2]
 *
 * The second character of the first two forms is not read. func_80008824 reads the same codes for the costume, and
 * func_8000A888(id, costume) gives the name (notes/facts_ovl3/a1.md: D_8004597C a slot, D_800A4038 and D_800A8958
 * the men's ids and costumes; that the ids are wrestlers' is the notes' reading). What the 8 entries of D_800BD900
 * stand for is not known here. Callers: func_800088D4 and func_80008968, whose C calls it without an argument; a0
 * still holds their own first argument, the code, at that point. */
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
