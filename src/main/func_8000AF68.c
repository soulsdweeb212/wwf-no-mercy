#include "common.h"

extern u8 D_800477E8[];
extern u8 D_800477E4[];
s32 func_8000AE78();

s32 func_8000AF68(void) {
    s32 c = func_8000AE78();
    s32 i;
    for (i = 0; D_800477E8[i] != 0; i++) {
        if (c == D_800477E8[i]) return i + 1;
    }
    return 0;
}

s32 func_8000AF08(void) {
    s32 c = func_8000AE78();
    s32 i;
    for (i = 0; D_800477E4[i * 2] != 0; i++) {
        if (c == D_800477E4[i * 2]) return D_800477E4[i * 2 + 1] + 1;
    }
    return 0;
}
