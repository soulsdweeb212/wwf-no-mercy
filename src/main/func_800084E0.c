/* func_800084E0: finds the glyph record of the character at a in one of three fonts. Suggested name:
 * getGlyph(a, flags).
 *
 *     i = func_80007E40(*a);                       the byte's index in the character table D_800457C0
 *     flags & 0x8000:  return D_80065E60 + i * 0x45;    the large font (24-pixel lines in func_80008E9C)
 *     flags & 0x2000:  return D_80065060 + i * 0x1E;
 *     otherwise:       return D_80064260 + i * 0x1E;    (these two have 14-pixel lines)
 *
 * Only the first byte is looked up, also for a two-byte character (func_80007F34). The code would return D_800458C0
 * (large font) or D_80045880 for a negative i, but func_80007E40 never returns a negative number (it answers 0 for a
 * byte that is not in the table), so neither is ever returned, and the NULL tests of the two callers never succeed:
 * func_80008594, which measures a character, and func_80008AEC, which draws one. A record starts with the glyph's
 * first and last column (bytes 0 and 1 in the large font, the two halves of byte 1 in the others; func_80008594). */
#include "common.h"

extern s32 func_80007E40(u8);
extern u8 D_80045880[], D_800458C0[], D_80064260[], D_80065060[], D_80065E60[];

s32 func_80008630(s32 c);

u8 *func_800084E0(u8 *a, s32 f) {
    s32 i = func_80007E40(*a);
    if (f & 0x8000) {
        if (i >= 0) return D_80065E60 + i * 0x45;
        return D_800458C0;
    }
    if (f & 0x2000) {
        if (i >= 0) return D_80065060 + i * 0x1E;
        return D_80045880;
    }
    if (i >= 0) return D_80064260 + i * 0x1E;
    return D_80045880;
}
