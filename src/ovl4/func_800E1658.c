#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E1540 */
s32 func_800E1540(s32, s32, s32, s32);
#endif
s32 func_800E15E0(void *, s32, s32);
u8 func_800E161C(s32);
extern char D_80155F90;

#ifdef TARGET_PC /* on PC, arg0 is the address of the picture that func_800E1540 writes to */
s32 func_800E1658(u8 *arg0, s32 arg1, u8 arg2) {
#else
s32 func_800E1658(s32 arg0, s32 arg1, u8 arg2) {
#endif
    s32 b, a, i, j, x, y;
    s32 v;
    b = 0;
    a = 5;
    v = func_800E161C(arg2);
    x = (v & 0xF) * 10;
    y = v & 0xF0;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 10; j++) {
            if (func_800E15E0(&D_80155F90, x + j, y + i) & 0xFF) {
                func_800E1540(arg0, arg1 + j, i, 0xF);
                if (j < a) a = j;
                if (b < j) b = j;
            }
        }
    }
    return arg1 + a + b + 2;
}
