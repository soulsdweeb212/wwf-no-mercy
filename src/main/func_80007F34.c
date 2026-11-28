#include "common.h"

extern char D_80045964[];
s32 func_80007F34(u8 *);

char *func_80007F80(s32 a);

s32 func_80007F34(u8 *p) {
    switch (*p & 0xF0) {
    case 0x80:
    case 0x90:
    case 0xE0:
    case 0xF0:
        return 2;
    }
    return 1;
}


