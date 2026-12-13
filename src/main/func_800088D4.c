/* func_800088D4: the width in pixels of the name that a name code stands for. Suggested name:
 * nameCodeWidth(code, flags).
 *
 *     name = func_8000A888(func_80008720(code), func_80008824(code));
 *     for each character of name (1 or 2 bytes, func_80007F34): width += func_80008594(character, flags);
 *     return width;
 *
 * flags are the text flags that func_80008594 reads (0x8000 the large font, 4 a fixed width, ...). Only caller:
 * func_80008E9C, which measures a text and calls this for each "%xyz". The C calls func_80008720 without an argument;
 * the assembly shows that a0 still holds code there. func_80008968 draws the same name. */
#include "common.h"

s32 func_80007F34(u8 *);
s32 func_80008594(u8 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008720, func_80008824 and func_8000A888 */
s32 func_80008720();
s32 func_80008824(s32);
u8 *func_8000A888(s32, s32);
#endif

#ifdef TARGET_PC
/* PC: the first parameter is the address of the name code, an s32 on the N64. */
s32 func_800088D4(u8 *arg0, s32 arg1) {
#else
s32 func_800088D4(s32 arg0, s32 arg1) {
#endif
    s32 id;
    s32 w;
    s32 width;
    u8 *p;

#ifdef TARGET_PC
    /* PC: the N64 code leaves arg0 in a0 for func_80008720. */
    id = func_80008720(arg0);
#else
    id = func_80008720();
#endif
    p = func_8000A888(id, func_80008824(arg0));
    width = 0;
    if (*p != 0) {
        do {
            w = func_80008594(p, arg1);
            p = &p[func_80007F34(p)];
            width += w;
        } while (*p != 0);
    }
    return width;
}
