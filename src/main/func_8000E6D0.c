#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001A78, func_8000E1D8 and D_80047EB2 */
extern int func_80001A78(int, u8 *);
extern s16 D_80047EB2;
extern void func_8000E1D8(int, int, int, int, f32, f32, f32, f32, int);
#endif

void func_8000E6D0(u8 a, u8 b, u8 c, u8 d) {
    u8 buf[4];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    func_80001A78(0, buf);
    D_80047EB2 = 1;
}



