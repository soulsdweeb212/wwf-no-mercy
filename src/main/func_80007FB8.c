#include "common.h"

s32 func_80007F94(u8 *);

u8 *func_80007FB8(u8 *arg0) {
    u8 *var_s0;

    var_s0 = arg0;
loop_1:
    if (*var_s0 != 0) {
        var_s0 += 1;
        goto loop_1;
    }
    func_80007F94(var_s0);
    return var_s0;
}
