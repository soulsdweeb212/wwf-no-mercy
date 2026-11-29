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

M2C_UNK func_8000A3B8(void **);                     /* extern */
M2C_UNK func_800DCD28_ovl1(void **, s32, M2C_UNK, M2C_UNK, s32, s32, s32, s32, s32, s32); /* extern */
void *func_800DF3BC_ovl1(M2C_UNK, s32);             /* extern */
extern M2C_UNK D_F3748;
extern M2C_UNK D_F3780;
extern M2C_UNK D_F37B0;

void func_800DCF74_ovl1(void **arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3, s32 arg4, s32 arg5, s32 arg6) {
    void *sp28;
    void *temp_a0;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;

    sp28 = *arg0;
    temp_v0 = func_800DF3BC_ovl1(arg1, arg5);
    if (temp_v0 != NULL) {
        temp_v1 = sp28;
        sp28 = temp_v1 + 8;
        M2C_FIELD(temp_v1, M2C_UNK **, 4) = &D_F3780;
        M2C_FIELD(temp_v1, s32 *, 0) = 0xDE000000;
        sp28 = temp_v1 + 0x10;
        M2C_FIELD(temp_v1, s32 *, 8) = 0xDE000000;
        M2C_FIELD(temp_v1, M2C_UNK **, 0xC) = &D_F3748;
        func_8000A3B8(&sp28);
        func_800DCD28_ovl1(&sp28, M2C_FIELD(temp_v0, s32 *, 4), arg2, arg3, (s32) M2C_FIELD(temp_v0, s16 *, 0xC), (s32) M2C_FIELD(temp_v0, s16 *, 0xE), (s32) M2C_FIELD(temp_v0, s16 *, 0x10), arg4, arg5, arg6);
        temp_v1_2 = sp28;
        temp_a0 = temp_v1_2 + 8;
        sp28 = temp_a0;
        M2C_FIELD(temp_v1_2, s32 *, 0) = 0xDE000000;
        M2C_FIELD(temp_v1_2, M2C_UNK **, 4) = &D_F37B0;
        *arg0 = temp_a0;
    }
}