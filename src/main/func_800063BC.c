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

u64 bits_read(M2C_UNK, M2C_UNK, M2C_UNK);       /* extern */

void func_800063BC(void *arg0, M2C_UNK arg1) {
    bits_read(0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 1) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 2) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 3) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 4) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 5) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 6) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 7) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 8) = (s8) (u32) bits_read(arg1, 5, 1);
    M2C_FIELD(arg0, s8 *, 9) = (s8) (u32) bits_read(arg1, 6, 1);
    M2C_FIELD(arg0, s8 *, 0xA) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0xB) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0xC) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0xE) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0xF) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x10) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x11) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x12) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x13) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x14) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x15) = (s8) (u32) bits_read(arg1, 5, 1);
    M2C_FIELD(arg0, s8 *, 0x16) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x17) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x18) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x19) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x1A) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (u32) bits_read(arg1, 9, 1);
    M2C_FIELD(arg0, s8 *, 0x1E) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x1F) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s16 *, 0x20) = (s16) (u32) bits_read(arg1, 9, 1);
    M2C_FIELD(arg0, s8 *, 0x22) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x23) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x24) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x25) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x26) = (s8) (u32) bits_read(arg1, 4, 1);
    M2C_FIELD(arg0, s8 *, 0x27) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s16 *, 0x28) = (s16) (u32) bits_read(arg1, 0xC, 1);
    M2C_FIELD(arg0, s16 *, 0x2A) = (s16) (u32) bits_read(arg1, 0xC, 1);
    M2C_FIELD(arg0, s16 *, 0x2C) = (s16) (u32) bits_read(arg1, 0xC, 1);
    M2C_FIELD(arg0, s16 *, 0x2E) = (s16) (u32) bits_read(arg1, 0xC, 1);
    M2C_FIELD(arg0, s8 *, 0x30) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x31) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x32) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, s8 *, 0x33) = (s8) (u32) bits_read(arg1, 3, 1);
    M2C_FIELD(arg0, u32 *, 0x34) = (u32) bits_read(arg1, 0x20, 1);
    M2C_FIELD(arg0, u32 *, 0x38) = (u32) bits_read(arg1, 1, 1);
    M2C_FIELD(arg0, s16 *, 0x3C) = (s16) (u32) bits_read(arg1, 1, 1);
    M2C_FIELD(arg0, s8 *, 0x3E) = (s8) (u32) bits_read(arg1, 4, 1);
}
