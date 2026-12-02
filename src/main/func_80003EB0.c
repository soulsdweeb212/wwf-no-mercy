#include "common.h"

s16 func_80003E90(s16);

s16 func_80003EB0(s16 arg0, s16 arg1) {
    s16 a;
    s16 b;

    a = func_80003E90(arg0);
    b = func_80003E90(arg1);
    if (b < a) {
        b += 8;
    }
    return (s16) (b - a);
}
