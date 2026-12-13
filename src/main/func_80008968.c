/* func_80008968: draws the name that a name code stands for into a 4-bit image and returns its width in pixels.
 * Suggested name: drawNameCode(code, dst, x, y, pitch, flags).
 *
 *     name = func_8000A888(func_80008720(code), func_80008824(code));
 *     for each character of name (func_80007F34):
 *         w = func_80008AEC(character, dst, x, y, pitch, flags);  x = (flags & 2) ? x - w : x + w;  width += w;
 *     return width;
 *
 * func_80008AEC draws one glyph into dst, two pixels to a byte, rows pitch pixels apart. With flags bit 1 the pen moves
 * to the left, and func_80008AEC then also steps through a glyph's pixels to the left. Only caller: func_800090CC,
 * which draws a text and calls this for each "%xyz". As in func_800088D4, func_80008720 gets code through a0,
 * although its C passes nothing. */
#include "common.h"

s32 func_80007F34(u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008720, func_80008824, func_80008AEC and func_8000A888 */
s32 func_80008720();
s32 func_80008824(s32);
s32 func_80008AEC(u8 *, s32, s32, s32, s32, s32);
u8 *func_8000A888(s32, s32);
#endif

#ifdef TARGET_PC
/* PC: arg0 and arg1 are addresses (the name code and the image), s32 on the N64. */
s32 func_80008968(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
#else
s32 func_80008968(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
#endif
    s32 id;
    s32 w;
    s32 width;
    u8 *p;
    s32 x;

#ifdef TARGET_PC
    /* PC: the N64 code leaves arg0 in a0 for func_80008720. */
    id = func_80008720(arg0);
#else
    id = func_80008720();
#endif
    p = func_8000A888(id, func_80008824(arg0));
    width = 0;
    x = arg2;
    if (*p != 0) {
        do {
            w = func_80008AEC(p, arg1, x, arg3, arg4, arg5);
            p = &p[func_80007F34(p)];
            if (arg5 & 2) {
                x -= w;
            } else {
                x += w;
            }
            width += w;
        } while (*p != 0);
    }
    return width;
}
