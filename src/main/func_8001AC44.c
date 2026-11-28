#include "common.h"

/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK func_800266D0(M2C_UNK *, s32, M2C_UNK);     /* extern */
s8 func_80026798(M2C_UNK *, M2C_UNK);               /* extern */

void func_8001AC44(s32 arg0, void *arg1) {
    M2C_UNK sp10;

    func_800266D0(&sp10, arg0, 0x17);
    M2C_FIELD(arg1, s8 *, 0) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 1) = func_80026798(&sp10, 3);
    M2C_FIELD(arg1, s8 *, 3) = func_80026798(&sp10, 7);
    M2C_FIELD(arg1, s8 *, 4) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 5) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 6) = func_80026798(&sp10, 7);
    M2C_FIELD(arg1, s8 *, 7) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 8) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 9) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0xA) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0xB) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0xC) = func_80026798(&sp10, 4);
    M2C_FIELD(arg1, s8 *, 0xF) = func_80026798(&sp10, 7);
    M2C_FIELD(arg1, s8 *, 0x12) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x13) = func_80026798(&sp10, 3);
    M2C_FIELD(arg1, s8 *, 0x15) = func_80026798(&sp10, 6);
    M2C_FIELD(arg1, s8 *, 0x18) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x1B) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x1E) = func_80026798(&sp10, 3);
    M2C_FIELD(arg1, s8 *, 0x1F) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x21) = func_80026798(&sp10, 3);
    M2C_FIELD(arg1, s8 *, 0x22) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x24) = func_80026798(&sp10, 3);
    M2C_FIELD(arg1, s8 *, 0x25) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x27) = func_80026798(&sp10, 3);
    M2C_FIELD(arg1, s8 *, 0x28) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x2A) = func_80026798(&sp10, 4);
    M2C_FIELD(arg1, s8 *, 0x2B) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x2D) = func_80026798(&sp10, 4);
    M2C_FIELD(arg1, s8 *, 0x2E) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x30) = func_80026798(&sp10, 6);
    M2C_FIELD(arg1, s8 *, 0x31) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x32) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x33) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x36) = func_80026798(&sp10, 3);
    M2C_FIELD(arg1, s8 *, 0x37) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x39) = func_80026798(&sp10, 5);
    M2C_FIELD(arg1, s8 *, 0x3C) = func_80026798(&sp10, 7);
}
