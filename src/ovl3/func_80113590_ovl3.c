#include "common.h"

char *func_80007F94(char *, char *);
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
    if (sign < 0) {
        func_80007F94(p, (char *) sign);
    }
    out = func_800080B8(out, width - func_80009934(buf, 0, font));
    return func_80007F94(out, buf);
}
