#include "common.h"

s32 func_80005C28();
s32 func_80038EF0(s32 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8004365C, the address of the controllers' queue (s32 *) */
extern s32 D_8004365C;
#endif
extern s32 D_80063270;

void func_8000512C(void) {
    if (D_8004365C != 0) {
        func_80038EF0(&D_80063270, 0);
        func_80005C28();
        D_8004365C = 0;
    }
}
