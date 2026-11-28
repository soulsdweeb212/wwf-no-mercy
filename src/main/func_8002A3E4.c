#include "common.h"

u8 *func_8002A1E0(u8 *obj, u8 *p);

void func_8002A174(u8 *obj, u8 *p);

extern f64 D_80055F38;

u8 *func_8002A0E4(u8 *obj, u8 *p);

s8 func_800293DC(u8);

u8 *func_8002A3E4(u8 *obj, u8 *p) {
    s8 v = func_800293DC(*p++);
    *(s8 *)(obj + 0xBD) = v;
    *(s8 *)(obj + 0xBD) = v + *p++;
    return p;
}
