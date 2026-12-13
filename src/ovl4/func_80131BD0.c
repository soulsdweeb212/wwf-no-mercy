#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
extern void func_8012EE14(s32, s32, s32);
#endif

void func_80131BD0(s32 arg0, s32 arg1) {
    s32 i;
    s32 p;
    func_8012EE14(arg0 + 0xFC, arg1, arg0 + 0xFC);
    i = 1;
    p = 0x120;
    do {
        func_8012EE14(arg0 + p, arg1, arg0 + p);
        i++;
        p += 0xC;
    } while (i < 0x14);
}
