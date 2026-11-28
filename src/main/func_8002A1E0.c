#include "common.h"

u8 *func_8002A1E0(u8 *obj, u8 *p) {
    *(u8 *)(obj + 0xD8) = *p++;
    *(u8 *)(obj + 0xCE) = *p++;
    *(u8 *)(obj + 0xCF) = *p++;
    return p;
}


extern f64 D_80055F38;


s8 func_800293DC(u8);

