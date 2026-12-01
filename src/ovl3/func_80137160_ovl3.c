#include "common.h"

s32 func_8000AE78(s32);
s32 func_8000AF08(s32);

s32 func_80137160_ovl3(s32 arg0) {
    if (func_8000AE78(arg0) == 0) {
        return 0;
    }
    func_8000AF08(arg0);
    return 1;
}
