#include "common.h"

extern u8 D_80150810;

// 0 when the name is empty or only blanks
s32 func_8013EDB0_ovl3(u8 *arg0) {
    s32 n = 0;

    while (arg0[n] != 0) {
        n++;
    }
    goto test; /* goto kept: as while, for, if + do-while or for (;;) with if/else break, loop.c hoists the D_80150810 load (a temp, movable even past a jump); only a loop with no LOOP notes or a jump into it (multiple entry points) keeps it inside */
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
