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

M2C_UNK func_8002F470(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK osPfsAllocateFile(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32); /* extern */
M2C_UNK func_8003A050(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK osPfsReadWriteFile(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_8003A6B0(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_8003A850(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_8003ACF0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8003AE00(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK osPfsInitPak(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_8003B1D0(M2C_UNK);                     /* extern */

void func_80005DE8(void) {
    osPfsAllocateFile(0, 0, 0, 0, 0, 0, 0);
    func_8003A050(0, 0, 0, 0, 0);
    func_8003A6B0(0, 0, 0);
    func_8003A850(0, 0, 0, 0, 0, 0);
    func_8003ACF0(0, 0);
    osPfsInitPak(0, 0, 0);
    func_8003AE00(0, 0, 0);
    func_8003B1D0(0);
    osPfsReadWriteFile(0, 0, 0, 0, 0, 0);
    func_8002F470(0, 0, 0);
}
