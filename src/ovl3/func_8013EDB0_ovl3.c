#include "common.h"

extern u8 D_80150810;

// 0 when the name is empty or only blanks
s32 func_8013EDB0_ovl3(u8 *arg0) {
    s32 n = 0;

    while (arg0[n] != 0) {
        n++;
    }
    goto test; // a structured loop is compiled differently (its exit test is copied or its exit block moved out)
loop:
    if (arg0[n - 1] != D_80150810) {
        return 1;
    }
    n--;
test:
    if (n != 0) {
        goto loop;
    }
    return 0;
}
