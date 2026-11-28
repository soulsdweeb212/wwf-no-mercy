#include "common.h"

extern char D_80045964[];
s32 func_80007F34(u8 *);

char *func_80007F80(s32 a) {
    return &D_80045964[a & 0xF];
}



