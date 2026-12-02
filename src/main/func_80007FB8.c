#include "common.h"

s32 func_80007F94(u8 *);

u8 *func_80007FB8(u8 *arg0) {
    u8 *ptr;

    ptr = arg0;
    for (;;) {
        if (*ptr != 0) {
            ptr += 1;
        } else {
            break;
        }
    }
    func_80007F94(ptr);
    return ptr;
}
