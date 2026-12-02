#include "common.h"

extern u8 D_80084018;

s32 func_80023190(void) {
    return ((u8) D_80084018 >> 7) ^ 1;
}
