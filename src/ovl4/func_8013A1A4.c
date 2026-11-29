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

M2C_UNK func_80017780(s16, M2C_UNK);                /* extern */
M2C_UNK func_800EB6D4(void *, M2C_UNK);             /* extern */
M2C_UNK func_800EC990(void *, void *, M2C_UNK);     /* extern */
M2C_UNK func_8012265C(void *, void *, M2C_UNK);     /* extern */
s32 func_80132FFC(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

s32 func_8013A1A4(void *arg0, void *arg1) {
    func_8012265C(arg1, arg0, 0);
    if (M2C_FIELD(arg1, s32 *, 0xC) != M2C_FIELD(arg0, s16 *, 0x9E)) {
        if (M2C_FIELD(arg0, u16 *, 0x8A) & 2) {
            if (M2C_FIELD(arg0, s32 *, 0x14) != 0x82) {
                if (func_80132FFC(arg0, 0, 0, 2) != 0) {
                    func_80017780(M2C_FIELD(arg0, s16 *, 0x9E), 0x15);
                    func_800EC990(arg0, arg1, 1);
                    func_800EB6D4(arg0, 0x68);
                    return 1;
                }
                /* Duplicate return node #11. Try simplifying control flow for better match */
                return 0;
            }
            /* Duplicate return node #11. Try simplifying control flow for better match */
            return 0;
        }
        if ((((M2C_FIELD(arg0, s32 *, 0x14) == 0x4C) && (M2C_FIELD(arg0, s16 *, 0xB2) < 3)) || (func_80132FFC(arg0, 0, 0, 2) != 0)) && !(M2C_FIELD(arg0, u8 *, 0xE9) & 1)) {
            func_80017780(M2C_FIELD(arg0, s16 *, 0x9E), 0x15);
            func_800EC990(arg0, arg1, 1);
            M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(arg1, s16 *, 0x9E);
            M2C_FIELD(arg1, s32 *, 0) = (s32) M2C_FIELD(arg0, s16 *, 0x9E);
            M2C_FIELD(arg1, s32 *, 8) = (s32) M2C_FIELD(arg0, s16 *, 0x9E);
            func_800EB6D4(arg0, 0x4C);
            M2C_FIELD(arg0, s32 *, 0x18) = 3;
            return 1;
        }
        /* Duplicate return node #11. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
