#include "common.h"

u8 func_8012CF58_ovl5(s16 arg0) {
    if ((arg0 >= 1 && arg0 <= 0x55) || (arg0 >= 0x9B && arg0 <= 0x9E) || (arg0 >= 0xEC && arg0 <= 0xFA)) {
        return 1;
    }
    return 0;
}
