#include "common.h"

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s16 func_8000AA24(s16, s16);                        /* extern */
s32 func_8000B530(s16, s16);                        /* extern */
M2C_UNK func_8001AC44(s32, void *);                 /* extern */

void func_80110340_ovl2(void *arg0) {
    func_8001AC44(func_8000B530(M2C_FIELD(arg0, s16 *, 0x264), M2C_FIELD(arg0, s16 *, 0x26C)) + 0x31, arg0 + 0x2AF);
    M2C_FIELD(arg0, s16 *, 0x2F0) = func_8000AA24(M2C_FIELD(arg0, s16 *, 0x264), M2C_FIELD(arg0, s16 *, 0x26C));
    if (!(M2C_FIELD(arg0, u16 *, 0x26A) & 4)) {
        M2C_FIELD(arg0, s8 *, 0x2B8) = 0;
    }
}