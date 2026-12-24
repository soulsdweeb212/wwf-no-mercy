#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 (with byte pointers) */
char *func_80007F94(char *, char *);
#endif
char *func_800096D0(char *, s32, s32);

/* func_80112EB4_ovl3 - name: writeCountJp(out, n)
 *
 * Writes the count n at out with Japanese marks: for 1 the word "\x8f\x89", else "\x91\xe6", n as digits; then
 * "\x91\xe3" (inferred: "first" or "the n-th time"). Returns the end.
 */
#ifdef TARGET_PC
/* PC: port_decls.h declares func_80007F94 with u8 pointers; this file's texts are char, the same bytes. */
char *func_80112EB4_ovl3(char *out, s32 n) {
    char *p;

    if (n == 1) {
        p = (char *)func_80007F94((u8 *)out, (u8 *)"\x8f\x89");
    } else {
        char *afterPrefix = (char *)func_80007F94((u8 *)out, (u8 *)"\x91\xe6");
        p = func_800096D0(afterPrefix, n, 0);
    }
    return (char *)func_80007F94((u8 *)p, (u8 *)"\x91\xe3");
}
#else
char *func_80112EB4_ovl3(char *out, s32 n) {
    char *p;

    if (n == 1) {
        p = func_80007F94(out, "\x8f\x89");
    } else {
        p = func_800096D0(func_80007F94(out, "\x91\xe6"), n, 0);
    }
    return func_80007F94(p, "\x91\xe3");
}
#endif
