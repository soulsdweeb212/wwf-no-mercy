#include "common.h"

s16 func_8012E550_ovl5(u8 arg0) {
    s16 ids[5] = {0x2DD9, 0x2DDB, 0x2DDA, 0x2DDD, 0x2DDF};

    if (arg0 >= 5) {
        arg0 = 0;
    }
    return ids[arg0];
}
