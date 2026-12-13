/* func_80008630: the value of a base-36 digit: '0' to '9' give 0 to 9, 'a' to 'z' and 'A' to 'Z' give 10 to 35, any
 * other character 0. Suggested name: digitValue(c).
 *
 * Only the low byte of c counts. The callers use it for hexadecimal digits: func_80008720 reads a three-digit id (the
 * "xyz" of "%xyz" in a text), func_80008E9C and func_800090CC read n, the width in pixels of a "#n" space;
 * func_80008D6C and func_80009958 call it too. A letter after f is not refused: 'g' gives 16. The file declares
 * functions and data it does not use. */
#include "common.h"

extern s32 func_80007E40(u8);
extern u8 D_80045880[], D_800458C0[], D_80064260[], D_80065060[], D_80065E60[];

s32 func_80008630(s32 c) {
    u8 d = c;
    if ((u8)(c - 0x30) < 10) return d - 0x30;
    if ((u8)(c - 0x61) < 26) return d - 0x57;
    if ((u8)(c - 0x41) < 26) return d - 0x37;
    return 0;
}

