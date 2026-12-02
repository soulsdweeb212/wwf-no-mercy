#include "common.h"

s32 func_80137D90(void *);
s32 func_80138C54(void *);

s32 func_80138BE0(u8 *arg0) {
    u16 t;
    if (arg0[0xE9] & 0x10) {
        return 1;
    }
    t = *(u16 *)(arg0 + 0x96);
    if (t & 0xC0) {
        if (!(t & 0x400)) {
            return 1;
        }
    } else {
        if (func_80137D90(arg0)) {
            return 1;
        }
        if (func_80138C54(arg0)) {
            return 1;
        }
    }
    return 0;
}
