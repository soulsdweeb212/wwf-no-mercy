#include "common.h"

s32 func_8003E2D0();
s32 func_80034AE0();
s32 func_8003FBE0();

char *strchr(char *p, char c) {
    while (*p != c) {
        if (*p++ == 0) return 0;
    }
    return p;
}



