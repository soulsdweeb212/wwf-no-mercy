#include "common.h"

/* Originally func_8003D780 (its address name in decompdecomp's split assembly); the name strchr comes from decompdecomp's symbol list. */

s32 func_8003E2D0();
s32 func_80034AE0();
s32 func_8003FBE0();

char *strchr(char *p, char c) {
    while (*p != c) {
        if (*p++ == 0) return 0;
    }
    return p;
}



