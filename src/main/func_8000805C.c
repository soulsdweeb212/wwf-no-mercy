#include "common.h"

extern char D_80045964[];
s32 func_80007F34(u8 *);

char *func_80007F80(s32 a);

s32 func_80007F34(u8 *p);

u8 *func_80007FF8(u8 *p);

s32 func_8000805C(u8 *p) {
    s32 n = 1;
    while (*p != 0) {
        n += (*p == 0xA);
        p += func_80007F34(p);
    }
    return n;
}
