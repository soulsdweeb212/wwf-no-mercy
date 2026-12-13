#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94, func_80009594 and func_80009654 */
char *func_80007F94(char *, char *);
char *func_80009594(u16);
s32 func_80009654(s32, u16);
#endif
extern char D_80045964[];
extern char D_80045974[];

char *func_800096D0(char *p, s32 n, s16 flags) {
    s32 div;
    s32 t;

    if (n & 0x200000) {
        n = -n & 0x3FFFFF;
        *p++ = '-';
    }
    if ((flags & 0x8C0) == 0x880) {
        *p++ = 'v';
    }
    *p = '0';
    div = func_80009654(n, flags);
    if ((flags & 0x8C0) == 0x800) {
        *p++ = D_80045964[(n / 12) % 10];
        *p++ = '\'';
        if ((n % 12) / 10 != 0) {
            *p++ = D_80045964[(n % 12) / 10];
        }
        *p++ = D_80045964[(n % 12) % 10];
        *p = 0;
    } else {
        for (; div != 0; div /= 10) {
            t = (n / div) % 10;
            if (div < 10 && (flags & 0x8C0) == 0x80) {
                *p++ = D_80045974[0];
            }
            *p++ = D_80045964[t];
            *p = 0;
        }
    }
    if (flags & 0x8C0) {
#ifdef TARGET_PC
        /* PC: port_decls.h declares func_80007F94 with byte pointers. */
        p = (char *)func_80007F94((u8 *)p, (u8 *)func_80009594(flags));
#else
        p = func_80007F94(p, func_80009594(flags));
#endif
    }
    *p = 0;
    return p;
}
