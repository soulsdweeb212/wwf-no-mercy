#include "common.h"

u8 *func_80007FF8(u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 and func_800DD740_ovl1 */
void func_800DD5A4_ovl1(u8 *, s32, s32, s32, s32);
u8 *func_800DD740_ovl1(s32);
#endif
extern s32 D_8009ED18;

/* func_800EA504_ovl1 - name: typeOutLines(code, x, row)
 *
 * Draws the lines of text code (func_800DD740_ovl1) one under another from row row, a line each time the frame counter
 * D_8009ED18 passes it (skipping empty lines).
 */
void func_800EA504_ovl1(s32 arg0, s32 arg1, s32 arg2) {
    s32 n = arg2;
    u8 *s = func_800DD740_ovl1(arg0);

    if (s != NULL) {
        while (*s != 0) {
            if (D_8009ED18 < n) {
                break;
            }
            if (*s != 0xA) {
#ifdef TARGET_PC
                /* PC: the line's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
                func_800DD5A4_ovl1(menu_key_text(s), arg1 + 0x30, arg2 * 0xE + 0x2A, 0x31, 4);
#else
                func_800DD5A4_ovl1(s, arg1 + 0x30, arg2 * 0xE + 0x2A, 0x31, 4);
#endif
                n++;
            }
            s = func_80007FF8(s);
            arg2++;
        }
    }
}
