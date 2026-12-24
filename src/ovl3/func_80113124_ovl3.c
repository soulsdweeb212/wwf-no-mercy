#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 (with byte pointers) */
char *func_80007F94(char *, char *);
#endif
char *func_800096D0(char *, s32, s32);

/* func_80113124_ovl3 - name: writeOrdinal(out, n)
 *
 * Writes (n & 0xFF) + 1 as an English ordinal at out: "1st", "2nd", "3rd", then "th" for every other number (also
 * 11, 12, 13). Returns the end.
 */
char *func_80113124_ovl3(char *p, s32 arg1) {
    s32 n = (arg1 & 0xFF) + 1;

    p = func_800096D0(p, n, 0);
#ifdef TARGET_PC
    /* PC: port_decls.h declares func_80007F94 with u8 pointers; this file's texts are char, the same bytes. */
    switch (n) {
    case 1:
        p = (char *)func_80007F94((u8 *)p, (u8 *)"st");
        break;
    case 2:
        p = (char *)func_80007F94((u8 *)p, (u8 *)"nd");
        break;
    case 3:
        p = (char *)func_80007F94((u8 *)p, (u8 *)"rd");
        break;
    default:
        p = (char *)func_80007F94((u8 *)p, (u8 *)"th");
        break;
    }
#else
    switch (n) {
    case 1:
        p = func_80007F94(p, "st");
        break;
    case 2:
        p = func_80007F94(p, "nd");
        break;
    case 3:
        p = func_80007F94(p, "rd");
        break;
    default:
        p = func_80007F94(p, "th");
        break;
    }
#endif
    return p;
}
