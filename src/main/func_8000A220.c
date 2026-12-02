#include "common.h"

s32 func_80008214(u32);
extern u32 D_8009EDD8;

void func_8000A220(u32 *arg0) {
    u32 temp_a0;

    temp_a0 = *arg0;
    if (temp_a0 != 0) {
        if ((temp_a0 >= (u32) D_8009EDD8) && (temp_a0 < (u32) (D_8009EDD8 + 0xDC0))) {
            func_80008214(temp_a0);
        }
        *arg0 = -1U;
    }
}
