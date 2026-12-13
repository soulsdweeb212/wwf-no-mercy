#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001A78 and D_80047EB2 */
extern int func_80001A78(int, u8 *);
extern s16 D_80047EB2;
#endif

void func_8000E70C(void) {
    u8 buf[4];
    u32 i;
    buf[0] = 0x80;
    buf[1] = 0x80;
    buf[2] = 0x80;
    buf[3] = 0xFF;
    i = 0;
    do {
        func_80001A78(i & 0xFF, buf);
        i++;
    } while (i < 4);
    D_80047EB2 = 0;
}
