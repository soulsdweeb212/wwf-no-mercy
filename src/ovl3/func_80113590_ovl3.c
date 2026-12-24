#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 (with byte pointers) */
char *func_80007F94(char *, char *);
#endif
char *func_800080B8(char *, s32);
char *func_800096D0(char *, s32, s32);
u16 func_80009934(char *, u16, s32);

/* func_80113590_ovl3 - name: writeNumberRight(out, n, sign, font, width)
 *
 * Writes n as digits, right-aligned in width pixels of font, at out and returns the end. sign 1 puts '-' in front,
 * 2 '+'; on the N64 a negative sign is the address of a text to add after the digits.
 *
 * Worth knowing:
 *   - The only caller, func_80113644_ovl3, passes sign 0.
 */
char *func_80113590_ovl3(char *out, s32 n, s32 sign, s32 font, s32 width) {
    char buf[0x10];
    s32 flags = 0;
    char *p = buf;

    if (sign > 0) {
        buf[0] = (sign == 2) ? '+' : '-';
        p = &buf[1];
        flags = 0xC0;
    }
    p = func_800096D0(p, n, flags);
#ifdef TARGET_PC
    /* PC: on the N64 a negative sign is the address of a text to add after the number (addresses from 0x80000000 on
     * are negative as an s32). A 64-bit address does not fit in an s32, and the only caller, func_80113644_ovl3,
     * passes 0, so the PC stops the program if that ever changes. port_decls.h declares func_80007F94 with u8
     * pointers; this file's texts are char, the same bytes. */
    if (sign < 0) {
        port_fatal("func_80113590_ovl3: sign %d would be the address of a text on the N64", sign);
    }
    out = func_800080B8(out, width - func_80009934(buf, 0, font));
    return (char *)func_80007F94((u8 *)out, (u8 *)buf);
#else
    if (sign < 0) {
        func_80007F94(p, (char *) sign);
    }
    out = func_800080B8(out, width - func_80009934(buf, 0, font));
    return func_80007F94(out, buf);
#endif
}
