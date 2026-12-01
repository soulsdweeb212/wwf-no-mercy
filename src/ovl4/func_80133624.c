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

M2C_UNK func_8012F660(void *, M2C_UNK);             /* extern */
M2C_UNK func_801336D4(void *);                      /* extern */
s32 func_80133C58(void *);                          /* extern */

void func_80133624(void *arg0) {
    s32 temp_v1_2;
    void *temp_v1;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
    M2C_FIELD(temp_v1, u16 *, 0x82) = (u16) (M2C_FIELD(temp_v1, u16 *, 0x82) | 0x1000);
    temp_v1_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0x18);
    switch (temp_v1_2) {                            /* irregular */
    case 0:
        func_801336D4(arg0);
        temp_v1_3 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1_3, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_3, s32 *, 0x18) + 1);
        /* fallthrough */
    case 1:
        if (func_80133C58(arg0) != 0) {
            temp_v1_4 = M2C_FIELD(arg0, void **, 0x2C);
            M2C_FIELD(temp_v1_4, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_4, s32 *, 0x18) + 1);
            return;
        }
        return;
    case 2:
        func_8012F660(arg0, 0x200);
        break;
    }
}