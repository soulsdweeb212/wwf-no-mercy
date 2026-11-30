#include "common.h"

s16 func_8012E5AC_ovl5(u8 arg0) {
    s16 ids[5] = {0x2E3F, 0x2E3F, 0x2E3F, 0x2E40, 0x2E41};

    if (arg0 >= 5) {
        arg0 = 0;
    }
    return ids[arg0];
}
