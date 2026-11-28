#include "common.h"

extern char D_80045964[];
s32 func_80007F34(u8 *);

char *func_80007F80(s32 a);

s32 func_80007F34(u8 *p);

u8 *func_80007FF8(u8 *p) {
    while (*p != 0) {
        if (*p == 0xA) {
            p++;
            break;
        }
        p += func_80007F34(p);
    }
    return p;
}

