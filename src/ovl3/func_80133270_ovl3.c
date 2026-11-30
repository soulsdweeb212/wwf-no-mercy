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

extern M2C_UNK D_800A9478;

s32 func_80133270_ovl3(void *arg0) {
    s32 var_a2;
    u8 temp_a1;
    u8 temp_v0;
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, u8 *, 3);
    var_a2 = 0;
    if (temp_v1 == 1) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 4);
        if (temp_v0 == temp_v1) {
            temp_v1_2 = M2C_FIELD(arg0, u8 *, 5);
            if (temp_v1_2 == temp_v0) {
                temp_a1 = M2C_FIELD(arg0, u8 *, 7);
                if ((temp_a1 == temp_v1_2) && (M2C_FIELD(arg0, u8 *, 8) != temp_a1) && !(M2C_FIELD(&D_800A9478, s32 *, 0x104) & 0x50)) {
                    if (!(M2C_FIELD(&D_800A9478, s32 *, 0x104) & 0x200)) {
                        if (M2C_FIELD(arg0, u8 *, 1) == 5) {
                            if ((u8) M2C_FIELD(arg0, u8 *, 2) < 2U) {

                            } else {
                                goto block_11;
                            }
                        }
                    } else if (M2C_FIELD(arg0, u8 *, 2) != 0) {
block_11:
                        var_a2 = -1;
                    }
                }
            }
        }
    }
    return var_a2;
}