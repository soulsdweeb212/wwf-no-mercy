#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CAA8 and func_8000D3F8 */
s32 func_8000CAA8(s32);
s32 func_8000D3F8(s32, s32);
#endif

void func_800154E0(s32 arg0, s32 arg1) {
    s32 obj;
    s32 man;
    u32 i;

    i = 0;
    man = arg0;
    obj = arg1;
    do {
        func_8000CAA8(obj);
        func_8000D3F8(man, obj);
        man += 0xDC;
        i += 1;
        obj += 0x34;
    } while (i < 0x14U);
}
