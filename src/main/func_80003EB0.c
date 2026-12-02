#include "common.h"

s16 func_80003E90(s16);

s16 func_80003EB0(s16 arg0, s16 arg1) {
    s16 temp_s0;
    s16 var_a0;

    temp_s0 = func_80003E90(arg0);
    var_a0 = func_80003E90(arg1);
    if (var_a0 < temp_s0) {
        var_a0 += 8;
    }
    return (s16) (var_a0 - temp_s0);
}
